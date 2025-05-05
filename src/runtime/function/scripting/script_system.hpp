#pragma once
#include "core/base/singleton_wrapper.hpp"
#include "core/base/ptr_macro.hpp"
#include "framework/object/object.hpp"
#include "framework/object/object_id.hpp"

#include "mono/jit/jit.h"
#include "mono/metadata/assembly.h"
#include <string>
#include <filesystem>

extern "C"
{
    typedef struct _MonoClass MonoClass;
    typedef struct _MonoObject MonoObject;
    typedef struct _MonoMethod MonoMethod;
    typedef struct _MonoAssembly MonoAssembly;
    typedef struct _MonoImage MonoImage;
    typedef struct _MonoClassField MonoClassField;
    typedef struct _MonoString MonoString;
}

namespace RMEngine
{
    // 字段类型枚举
    enum class ScriptFieldType
    {
        Unknown = 0,
        Float,
        Double,
        Bool,
        Char,
        Byte,
        Short,
        Int,
        Long,
        UByte,
        UShort,
        UInt,
        ULong,
        Vector2,
        Vector3,
        Vector4,
        GameObject,
    };
    // 字段访问属性枚举
    enum class ScriptFieldAccess
    {
        Public = 0,
        Private,
        Protected,
        Internal,
        ProtectedInternal,
    };

    // mono字段描述符
    struct ScriptField
    {
        std::string name;         // 字段名称
        ScriptFieldType type;     // 字段类型
        ScriptFieldAccess access; // 字段访问属性
        MonoClassField *field;    // Mono字段对象
    };

    // 字段实例对象，用于存储具体的值
    struct ScriptFieldInstance
    {
        ScriptField field; // 字段对象

        ScriptFieldInstance()
        {
            memset(m_buffer, 0, sizeof(m_buffer));
        }

        template <typename T>
        T getValue() const
        {
            // 断言数据长度是否符合要求
            static_assert(sizeof(T) <= sizeof(m_buffer), "Buffer size is not enough for the type.");

            T value = 0;
            memcpy(&value, m_buffer, sizeof(T));
            return value;
        }
        template <typename T>
        void setValue(const T &value)
        {
            // 断言数据长度是否符合要求
            static_assert(sizeof(T) <= sizeof(m_buffer), "Buffer size is not enough for the type.");

            memcpy(m_buffer, &value, sizeof(T));
        }

    private:
        // 十六字节的数据
        uint8_t m_buffer[16];
    };

    using ScriptFieldInstanceMap = std::unordered_map<std::string, ScriptFieldInstance>;

    // mono类描述符
    class ScriptClass
    {
    friend class ScriptSystem;
    friend class ScriptClassInstance;

    public:
        ScriptClass() = default;
        ScriptClass(const std::string &classNameSpace, const std::string &className, bool isCore = false);

        // 封装mono的接口
        MonoObject *createInstance();
        MonoClass *getMonoClass() const;
        MonoMethod *getMethod(const std::string &methodName, int paramCount = 0);
        MonoObject *invokeMethod(MonoObject *instance, MonoMethod *method, void **params = nullptr);

        const std::map<std::string, ScriptField> &getAllFields() const { return m_fields; }

    private:
        std::string m_class_name_space;
        std::string m_class_name;
        bool isCore;

        std::map<std::string, ScriptField> m_fields; // 字段列表

        MonoClass *m_mono_class = nullptr;
    };

    class ScriptClassInstance
    {
    public:
        ScriptClassInstance(Ptr<ScriptClass>, Ptr<GameObject>);

        // 实体
        void InvokeOnCreate();
        void InvokeOnStart();
        void InvokeOnUpdate(float dt);

        // 获取类描述符
        Ptr<ScriptClass> getScriptClassDesc() const { return m_script_class; }
        // 获取c#托管对象实例
        MonoObject *getManagedObject() const { return m_mono_instance; }

        template <typename T>
        T getFieldValue(const std::string &fieldName) const
        {
            // 断言数据长度是否符合要求
            static_assert(sizeof(T) <= sizeof(m_buffer), "Buffer size is not enough for the type.");

            if (!getFieldValueInternal(fieldName, m_buffer))
                return T();
            return *reinterpret_cast<T *>(m_buffer);
        }

        template <typename T>
        void setFieldValue(const std::string &fieldName, T value)
        {
            // 断言数据长度是否符合要求
            static_assert(sizeof(T) <= sizeof(m_buffer), "Buffer size is not enough for the type.");

            setFieldValueInternal(fieldName, &value);
        }

    private:
        bool getFieldValueInternal(const std::string &fieldName, void *valueBuffer);
        bool setFieldValueInternal(const std::string &fieldName, void *valueBuffer);

        Ptr<ScriptClass> m_script_class; // 脚本类

        // mono相关
        MonoObject *m_mono_instance = nullptr;
        MonoMethod* m_consturctor_method = nullptr; 
        MonoMethod *m_onCreate_method = nullptr; 
        MonoMethod *m_onStart_method = nullptr;  
        MonoMethod *m_onUpdate_method = nullptr; 

        // 字段值读取缓冲
        inline static char m_buffer[16] = {0};
    };

    // 目前一个Go只能拥有一个MonoObject，因此可以用ObjectId进行索引
    /// TODO：后续需要修改整个框架和缓存结构，使得一个Go拥有多个
    class ScriptSystem : public Singleton<ScriptSystem>
    {
    friend class ScriptClass;
    friend class ScriptClassInstance;

    public:
        ScriptSystem() = default;
        ~ScriptSystem() = default;

        void init();
        void tick(float dt);
        void clear();

        // 程序集相关
        bool loadAppDomain();
        bool loadCoreAssembly();
        bool loadAppAssembly();
        void reloadAllAssemblies();

        void onPlayModeEnter();
        void onPlayModeStop();

        // 一些工具函数
        bool isClassDescExisted(const std::string &className) const;
        void createScriptObject(Ptr<GameObject> obj);
        void updateScriptObject(Ptr<GameObject> obj, float dt);

        Ptr<ScriptClassInstance> getObjectInstance(ObjectId);
        MonoObject *getMonoObject(ObjectId);
        Ptr<ScriptClass> getClassDesc(const std::string &className) const;
        std::unordered_map<ObjectId, Ptr<ScriptClassInstance>> &getAllScriptObjects();
        ScriptFieldInstanceMap &getFieldInstanceMap(ObjectId);

        MonoImage *getCoreAssemblyImage();
        MonoImage *getAppAssemblyImage();

        MonoString *createMonoString(const char *str);
        static std::string monoStringToString(MonoString *str);
        static char *scriptFieldTypeToString(ScriptFieldType type);
        static ScriptFieldType stringToScriptFieldType(std::string_view typeStr);

    private:
        void testMonoInternalCall();
        bool initMono();
        bool shutdownMono();
        void resetAllData();

        // 初始化类
        MonoObject *InstantiateClass(MonoClass *monoClass);
        // 缓存用户程序集中的所有类信息
        void loadAssemblyClasses();

        // 工具函数
        static char *readBytes(const std::filesystem::path &path, int32_t *outSize);
        static MonoAssembly *loadMonoAssembly(const std::filesystem::path&, bool loadPDB = false);
        static void printAssemblyTypes(MonoAssembly *assembly);

        // FIXME：后续全部由AssetManger或者ProjectManager（ConfigManager）来管理
        inline static std::filesystem::path CoreAssemblyPath = "C:\\Users\\90457\\Favorites\\Learning\\CG\\GAMES104\\rmEngine\\rmEngine\\src\\ScriptCore\\bin\\Debug\\ScriptCore.dll";
        inline static std::filesystem::path SystemAssemblyPath = "C:\\Users\\90457\\Favorites\\Learning\\CG\\GAMES104\\rmEngine\\rmEngine\\include\\3rdparty\\Mono\\lib\\4.5";
        inline static std::filesystem::path AppAssemblyPath = "C:\\Users\\90457\\Favorites\\Learning\\CG\\GAMES104\\rmEngine\\rmEngine\\asset\\script\\CSharpTesting.dll";
        MonoDomain *m_RootDomain = nullptr;
        MonoDomain *m_AppDomain = nullptr;

        // Mono内部数据存储
        MonoAssembly *m_CoreAssembly = nullptr;
        MonoImage *m_CoreAssemblyImage = nullptr;
        MonoAssembly *m_AppAssembly = nullptr;
        MonoImage *m_AppAssemblyImage = nullptr;

        // GameObject类信息
        ScriptClass GameObjectClassDesc; // GameObject类描述符

        // 类描述符、类实例、类字段实例缓存
        std::unordered_map<std::string, Ptr<ScriptClass>> m_classDescMap;          // 类描述符缓存
        std::unordered_map<ObjectId, Ptr<ScriptClassInstance>> m_classInstanceMap; // 类实例缓存
        std::unordered_map<ObjectId, ScriptFieldInstanceMap> m_fieldInstanceMap;   // 字段实例缓存

        // TODO:添加filewatcher，实现程序集改变后自动实现assembly重加载

        bool debug_enabled = false; // 是否开启debug模式
    };
} // namespace RMEngine
