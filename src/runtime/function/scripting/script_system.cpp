#include "script_system.hpp"
#include "core/base/macro.hpp"
#include "script_glue.hpp"
#include "framework/scene/scene_manager.hpp"

#include <fstream>
#include "mono/metadata/object.h"
#include "mono/metadata/mono-debug.h"
#include "mono/metadata/threads.h"
#include "mono/metadata/attrdefs.h"

namespace RMEngine
{
    static std::unordered_map<std::string, ScriptFieldType> s_ScriptFieldTypeMap =
        {
            {"System.Single", ScriptFieldType::Float},
            {"System.Double", ScriptFieldType::Double},
            {"System.Boolean", ScriptFieldType::Bool},
            {"System.Char", ScriptFieldType::Char},
            {"System.Int16", ScriptFieldType::Short},
            {"System.Int32", ScriptFieldType::Int},
            {"System.Int64", ScriptFieldType::Long},
            {"System.Byte", ScriptFieldType::Byte},
            {"System.UInt16", ScriptFieldType::UShort},
            {"System.UInt32", ScriptFieldType::UInt},
            {"System.UInt64", ScriptFieldType::ULong},

            {"RMEngine.Vector2", ScriptFieldType::Vector2},
            {"RMEngine.Vector3", ScriptFieldType::Vector3},
            {"RMEngine.Vector4", ScriptFieldType::Vector4},

            {"RMEngine.GameObject", ScriptFieldType::GameObject},
    };

    void ScriptSystem::testMonoInternalCall() {}

    void ScriptSystem::init()
    {
        // 加载root域
        initMono();

        // 加载AppDomain
        loadAppDomain();

        // 加载CoreAssembly
        loadCoreAssembly();
        printAssemblyTypes(m_CoreAssembly);

        // TODO: 改为只加载从AssetManager拿的路径中的第一个dll
        loadAppAssembly();
        printAssemblyTypes(m_AppAssembly);

        // 缓存GameObject类信息
        GameObjectClassDesc = ScriptClass("RMEngine", "GameObject", true);

        // 缓存程序集中的类信息和字段信息
        loadAssemblyClasses();

        // 注册所有组件函数和c++函数
        ScriptGlue::registerComponents();
        ScriptGlue::registerFunctions();
    }

    void ScriptSystem::tick(float deltaTime)
    {
        // TODO: 每帧检查项目中（特定文件夹中）未被编译的脚本
        // PlayMode时，按照生命周期，实例化各个C#脚本对象，并立马执行Awake方法
        // 每帧执行所有脚本的Update方法，并且在第一次调用Update前调用Start方法
        // 退出PlayMode时，调用所有脚本的OnDestroy方法
        // 目前单个实体的多个脚本执行顺序是随机的，后续可以提供排序的方式

        if (!SceneManager::getInstance().isPlayMode())
            return;

        auto &registry = SceneManager::getInstance().getCurrentScene()->getRegistry();
        auto view = registry.view<GameObjectBaseComponent, ScriptComponent>();
        view.each([&](auto entity, auto &go, auto &script)
                  {
            auto scriptObj = getObjectInstance(go.id);
            if (scriptObj == nullptr)
                return;
            scriptObj->InvokeOnUpdate(deltaTime); });
    }

    void ScriptSystem::clear()
    {
        shutdownMono();
        resetAllData();
    }

#pragma region ScriptClass相关函数
    ScriptClass::ScriptClass(const std::string &classNameSpace, const std::string &className, bool isCore)
        : m_class_name_space(classNameSpace), m_class_name(className), isCore(isCore)
    {
        auto assembly = isCore ? ScriptSystem::getInstance().getCoreAssemblyImage() : ScriptSystem::getInstance().getAppAssemblyImage();
        if (assembly == nullptr)
        {
            LOG_ERROR_CORE("Failed to get Mono assembly.");
            return;
        }
        m_mono_class = mono_class_from_name(assembly, classNameSpace.c_str(), className.c_str());
        if (m_mono_class == nullptr)
        {
            LOG_ERROR_CORE("Failed to get Mono class: {}.{}", classNameSpace, className);
            return;
        }

        // 获取所有字段信息
        int fieldCount = mono_class_num_fields(m_mono_class);
        LOG_DEBUG_CORE("Mono class {}.{} has {} fields.", classNameSpace, className, fieldCount);
        void *iterator = nullptr;
        while (MonoClassField *field = mono_class_get_fields(m_mono_class, &iterator))
        {
            const char *fieldName = mono_field_get_name(field);
            uint32_t flags = mono_field_get_flags(field);
            // 只处理public字段
            if (!(flags & MONO_FIELD_ATTR_PUBLIC))
                continue;

            const char *fieldType = mono_type_get_name(mono_field_get_type(field));
            ScriptFieldType type = ScriptSystem::stringToScriptFieldType(fieldType);
            m_fields[fieldName] = {fieldName, type, ScriptFieldAccess::Public, field};
            LOG_DEBUG_CORE("Field: {}.{}; Type: {}", classNameSpace, fieldName, fieldType);
        }
    }

    MonoObject *ScriptClass::createInstance()
    {
        if (m_mono_class == nullptr)
        {
            LOG_ERROR_CORE("Mono class is null.");
            return nullptr;
        }

        MonoObject *instance = ScriptSystem::getInstance().InstantiateClass(m_mono_class);
        if (instance == nullptr)
        {
            LOG_ERROR_CORE("Failed to create instance of Mono class.");
            return nullptr;
        }

        return instance;
    }

    MonoClass *ScriptClass::getMonoClass() const
    {
        if (m_mono_class == nullptr)
        {
            LOG_ERROR_CORE("Mono class is null.");
            return nullptr;
        }
        return m_mono_class;
    }

    MonoMethod *ScriptClass::getMethod(const std::string &methodName, int paramCount)
    {
        if (m_mono_class == nullptr)
        {
            LOG_ERROR_CORE("Mono class is null.");
            return nullptr;
        }

        MonoMethod *method = mono_class_get_method_from_name(m_mono_class, methodName.c_str(), paramCount);
        if (method == nullptr)
        {
            LOG_ERROR_CORE("Failed to get method: {} from Mono class.", methodName);
            return nullptr;
        }

        return method;
    }

    MonoObject *ScriptClass::invokeMethod(MonoObject *instance, MonoMethod *method, void **params)
    {
        if (instance == nullptr || method == nullptr)
        {
            LOG_ERROR_CORE("Mono instance or method is null.");
            return nullptr;
        }

        return mono_runtime_invoke(method, instance, params, nullptr);
    }

#pragma endregion

#pragma region ScriptClassInstance相关函数
    ScriptClassInstance::ScriptClassInstance(Ptr<ScriptClass> scriptClass, Ptr<GameObject> obj)
    {
        m_script_class = scriptClass;
        m_mono_instance = scriptClass->createInstance();
        if (m_mono_instance == nullptr)
        {
            LOG_ERROR_CORE("Failed to create Mono instance.");
            return;
        }

        // 所有函数默认提前清楚函数签名
        m_consturctor_method = ScriptSystem::getInstance().GameObjectClassDesc.getMethod(".ctor", 1);
        if (m_consturctor_method == nullptr)
        {
            LOG_ERROR_CORE("Failed to get constructor method from {}.{}",
                 m_script_class->m_class_name_space, m_script_class->m_class_name);
            return;
        }

        m_onCreate_method = m_script_class->getMethod("OnCreate", 0);
        if (m_onCreate_method == nullptr)
        {
            LOG_ERROR_CORE("Failed to get OnCreate method from Mono class.");
            return;
        }
        // m_onStart_method = m_script_class->getMethod("OnStart", 0);
        // if (m_onStart_method == nullptr)
        // {
        //     LOG_ERROR_CORE("Failed to get OnStart method from Mono class.");
        //     return;
        // }
        m_onUpdate_method = m_script_class->getMethod("OnUpdate", 1);
        if (m_onUpdate_method == nullptr)
        {
            LOG_ERROR_CORE("Failed to get OnUpdate method from Mono class.");
            return;
        }

        // 调用传入GoId进行构造函数调用
        {
            ObjectId id = obj->getId();
            void *param = &id;
            m_script_class->invokeMethod(m_mono_instance, m_consturctor_method, &param);
        }
    }

    void ScriptClassInstance::InvokeOnCreate()
    {
        if (m_onCreate_method == nullptr)
        {
            LOG_ERROR_CORE("OnCreate method is null.");
            return;
        }

        m_script_class->invokeMethod(m_mono_instance, m_onCreate_method, nullptr);
    }
    void ScriptClassInstance::InvokeOnStart()
    {
        if (m_onStart_method == nullptr)
        {
            LOG_ERROR_CORE("OnStart method is null.");
            return;
        }

        m_script_class->invokeMethod(m_mono_instance, m_onStart_method, nullptr);
    }
    void ScriptClassInstance::InvokeOnUpdate(float dt)
    {
        if (m_onUpdate_method == nullptr)
        {
            LOG_ERROR_CORE("OnUpdate method is null.");
            return;
        }

        void *param = &dt;
        m_script_class->invokeMethod(m_mono_instance, m_onUpdate_method, &param);
    }
    bool ScriptClassInstance::getFieldValueInternal(const std::string &fieldName, void *valueBuffer)
    {
        auto it = m_script_class->getAllFields().find(fieldName);
        if (it == m_script_class->getAllFields().end())
        {
            LOG_ERROR_CORE("Field {} not found in Mono class.", fieldName);
            return false;
        }

        const ScriptField &field = it->second;
        MonoClassField *monoField = field.field;
        if (monoField == nullptr)
        {
            LOG_ERROR_CORE("Mono field is null.");
            return false;
        }

        mono_field_get_value(m_mono_instance, monoField, valueBuffer);
        return true;
    }
    bool ScriptClassInstance::setFieldValueInternal(const std::string &fieldName, void *valueBuffer)
    {
        auto it = m_script_class->getAllFields().find(fieldName);
        if (it == m_script_class->getAllFields().end())
        {
            LOG_ERROR_CORE("Field {} not found in Mono class.", fieldName);
            return false;
        }

        const ScriptField &field = it->second;
        MonoClassField *monoField = field.field;
        if (monoField == nullptr)
        {
            LOG_ERROR_CORE("Mono field is null.");
            return false;
        }

        mono_field_set_value(m_mono_instance, monoField, valueBuffer);
        return true;
    }

#pragma endregion

#pragma region ScriptSystem相关函数
    bool ScriptSystem::initMono()
    {
        // 加载Mono运行时所需的DLL
        mono_set_assemblies_path(SystemAssemblyPath.string().c_str());

        // 初始化debug环境
        if (debug_enabled)
        {
            const char *argv[2] = {
                "--debugger-agent=transport=dt_socket,address=127.0.0.1:2550,server=y,suspend=n,loglevel=3,logfile=MonoDebugger.log",
                "--soft-breakpoints"};

            mono_jit_parse_options(2, (char **)argv);
            mono_debug_init(MONO_DEBUG_FORMAT_MONO);
        }

        // 初始化Mono运行时
        m_RootDomain = mono_jit_init("RmScriptRuntime");
        if (m_RootDomain == nullptr)
        {
            // Mono初始化失败
            RM_ASSERT(false, "Failed to initialize Mono runtime.");
            return false;
        }

        if (debug_enabled)
        {
            mono_debug_domain_create(m_RootDomain);
        }

        mono_thread_set_main(mono_thread_current());
        LOG_DEBUG_CORE("Mono initialized successfully.");
        return true;
    }

    bool ScriptSystem::shutdownMono()
    {
        // 借鉴的Hazel，后续可以进一步研究
        mono_domain_set(mono_get_root_domain(), false);
        mono_domain_unload(m_AppDomain);
        mono_jit_cleanup(mono_domain_get());

        LOG_DEBUG_CORE("Mono runtime cleaned up.");
        return true;
    }

    void ScriptSystem::resetAllData()
    {
        m_CoreAssembly = nullptr;
        m_CoreAssemblyImage = nullptr;
        m_AppAssembly = nullptr;
        m_AppAssemblyImage = nullptr;

        m_classDescMap.clear();
        m_classInstanceMap.clear();
        m_fieldInstanceMap.clear();
    }

    bool ScriptSystem::loadAppDomain()
    {
        // 重新加载应用Mono运行时
        m_AppDomain = mono_domain_create_appdomain("RmScriptRuntime", nullptr);
        if (m_AppDomain == nullptr)
        {
            LOG_ERROR_CORE("Failed to create Mono app domain.");
            return false;
        }

        mono_domain_set(m_AppDomain, true);
        return true;
    }
    bool ScriptSystem::loadCoreAssembly()
    {
        m_CoreAssembly = loadMonoAssembly(CoreAssemblyPath);
        if (m_CoreAssembly == nullptr)
        {
            LOG_ERROR_CORE("Failed to load CoreAssembly: {}", CoreAssemblyPath.string());
            return false;
        }
        m_CoreAssemblyImage = mono_assembly_get_image(m_CoreAssembly);
        if (m_CoreAssemblyImage == nullptr)
        {
            LOG_ERROR_CORE("Failed to get CoreAssembly image.");
            return false;
        }
        return true;
    }

    bool ScriptSystem::loadAppAssembly()
    {
        m_AppAssembly = loadMonoAssembly(AppAssemblyPath, true);
        if (m_AppAssembly == nullptr)
        {
            LOG_ERROR_CORE("Failed to load AppAssembly: {}", CoreAssemblyPath.string());
            return false;
        }
        m_AppAssemblyImage = mono_assembly_get_image(m_AppAssembly);
        if (m_AppAssemblyImage == nullptr)
        {
            LOG_ERROR_CORE("Failed to get AppAssembly image.");
            return false;
        }
        return true;
    }

    void ScriptSystem::reloadAllAssemblies()
    {
        mono_domain_set(mono_get_root_domain(), false);
        mono_domain_unload(m_AppDomain);

        loadAppDomain();
        loadCoreAssembly();
        loadAppAssembly();

        // TODO：注册所有组件函数和c++函数
    }

    void ScriptSystem::onPlayModeEnter()
    {
        // 为每个带有脚本组件的Go创建脚本实例
        auto currentScene = SceneManager::getInstance().getCurrentScene();
        if (currentScene == nullptr)
        {
            LOG_ERROR_CORE("Current scene is null.");
            return;
        }

        auto &Gos = currentScene->getGameObjects();
        for (auto &[id, obj] : Gos)
        {
            if (obj->hasComponent<ScriptComponent>())
            {
                createScriptObject(obj);
            }
        }
    }

    void ScriptSystem::onPlayModeStop()
    {
        // 结束运行，清除所有实例
        m_classInstanceMap.clear();
        // m_fieldInstanceMap.clear();
    }

    bool ScriptSystem::isClassDescExisted(const std::string &className) const
    {
        auto it = m_classDescMap.find(className);
        if (it != m_classDescMap.end())
        {
            return true;
        }
        return false;
    }

    MonoObject *ScriptSystem::InstantiateClass(MonoClass *monoClass)
    {
        if (monoClass == nullptr || m_AppDomain == nullptr)
        {
            LOG_ERROR_CORE("Mono class or AppDomain is null.");
            return nullptr;
        }

        MonoObject *instance = mono_object_new(m_AppDomain, monoClass);
        if (instance == nullptr)
        {
            LOG_ERROR_CORE("Failed to create Mono object instance.");
            return nullptr;
        }

        mono_runtime_object_init(instance);
        return instance;
    }

    void ScriptSystem::loadAssemblyClasses()
    {
        // 清空之前的缓存
        m_classDescMap.clear();

        const MonoTableInfo *typeDefinitionsTable = mono_image_get_table_info(m_AppAssemblyImage, MONO_TABLE_TYPEDEF);
        int32_t numTypes = mono_table_info_get_rows(typeDefinitionsTable);

        MonoClass *GoClass = GameObjectClassDesc.getMonoClass();

        for (int32_t i = 0; i < numTypes; i++)
        {
            uint32_t cols[MONO_TYPEDEF_SIZE];
            mono_metadata_decode_row(typeDefinitionsTable, i, cols, MONO_TYPEDEF_SIZE);

            const char *nameSpace = mono_metadata_string_heap(m_AppAssemblyImage, cols[MONO_TYPEDEF_NAMESPACE]);
            const char *className = mono_metadata_string_heap(m_AppAssemblyImage, cols[MONO_TYPEDEF_NAME]);
            std::string fullName;
            if (strlen(nameSpace) != 0)
                fullName = fmt::format("{}.{}", nameSpace, className);
            else
                fullName = className;

            MonoClass *monoClass = mono_class_from_name(m_AppAssemblyImage, nameSpace, className);

            // 如果是Go本身或者不是Go的派生类则不进行实例化
            if (monoClass == GoClass || !mono_class_is_subclass_of(monoClass, GoClass, false))
            {
                // GameObject类不需要缓存
                continue;
            }

            m_classDescMap[fullName] = std::make_shared<ScriptClass>(nameSpace, className);
        }
    }

    void ScriptSystem::createScriptObject(Ptr<GameObject> obj)
    {
        const auto &sc = obj->getComponent<ScriptComponent>();
        if (sc.className.empty())
        {
            LOG_ERROR_CORE("Script name is empty.");
            return;
        }

        // 如果存在在Assembly的类，则进行实例化
        if (!isClassDescExisted(sc.className))
        {
            LOG_ERROR_CORE("Script class {} doesn't exists.", sc.className);
            return;
        }

        ObjectId id = obj->getId();
        Ptr<ScriptClassInstance> scriptInstance = std::make_shared<ScriptClassInstance>(m_classDescMap[sc.className], obj);
        m_classInstanceMap[id] = scriptInstance;

        // 将缓存的字段实例复制到脚本实例中
        if (m_fieldInstanceMap.find(id) != m_fieldInstanceMap.end())
        {
            const auto &fieldInstanceMap = m_fieldInstanceMap[id];
            for (const auto &[name, fieldInstance] : fieldInstanceMap)
            {
                scriptInstance->setFieldValue(name, fieldInstance.getValue<void *>());
            }
        }

        // 调用OnCreate方法
        scriptInstance->InvokeOnCreate();
    }

    void ScriptSystem::updateScriptObject(Ptr<GameObject> obj, float dt)
    {
        auto it = m_classInstanceMap.find(obj->getId());
        if (it != m_classInstanceMap.end())
        {
            Ptr<ScriptClassInstance> scriptInstance = it->second;
            scriptInstance->InvokeOnUpdate(dt);
        }
        else
        {
            LOG_ERROR_CORE("Script instance not found for GameObject: {}", obj->getName());
        }
    }

    Ptr<ScriptClassInstance> ScriptSystem::getObjectInstance(ObjectId id)
    {
        auto it = m_classInstanceMap.find(id);
        if (it != m_classInstanceMap.end())
        {
            return it->second;
        }
        return nullptr;
    }

    MonoObject *ScriptSystem::getMonoObject(ObjectId id)
    {
        auto it = m_classInstanceMap.find(id);
        if (it != m_classInstanceMap.end())
        {
            return it->second->getManagedObject();
        }
        return nullptr;
    }

    Ptr<ScriptClass> ScriptSystem::getClassDesc(const std::string &className) const
    {
        auto it = m_classDescMap.find(className);
        if (it != m_classDescMap.end())
        {
            return it->second;
        }
        return nullptr;
    }

    std::unordered_map<ObjectId, Ptr<ScriptClassInstance>> &ScriptSystem::getAllScriptObjects()
    {
        return m_classInstanceMap;
    }

    ScriptFieldInstanceMap &ScriptSystem::getFieldInstanceMap(ObjectId id)
    {
        auto it = m_fieldInstanceMap.find(id);
        if (it != m_fieldInstanceMap.end())
        {
            return it->second;
        }
        return m_fieldInstanceMap[id]; // 返回一个空的map
    }

    MonoImage *ScriptSystem::getCoreAssemblyImage()
    {
        return m_CoreAssemblyImage;
    }

    MonoImage *ScriptSystem::getAppAssemblyImage()
    {
        return m_AppAssemblyImage;
    }

    MonoString *ScriptSystem::createMonoString(const char *str)
    {
        if (str == nullptr)
        {
            return nullptr;
        }
        return mono_string_new(m_AppDomain, str);
    }

    std::string ScriptSystem::monoStringToString(MonoString *str)
    {
        if (str == nullptr)
        {
            return std::string();
        }
        char *cStr = mono_string_to_utf8(str);
        std::string result(cStr);
        mono_free(cStr);
        return result;
    }

#pragma endregion

#pragma region 工具函数
    // 一些Mono程序集的加载函数
    char *ScriptSystem::readBytes(const std::filesystem::path &path, int32_t *outSize)
    {
        if (!std::filesystem::exists(path))
        {
            LOG_ERROR_CORE("File does not exist: {}", path.string());
            return nullptr;
        }

        std::ifstream stream(path, std::ios::binary | std::ios::ate);
        if (!stream)
        {
            LOG_ERROR_CORE("Failed to open file: {}", path.string());
            return nullptr;
        }

        std::streampos end = stream.tellg();
        stream.seekg(0, std::ios::beg);
        uint32_t size = end - stream.tellg();

        if (size == 0)
        {
            LOG_WARN_CORE("File is empty: {}", path.string());
            return nullptr;
        }

        char *buffer = new char[size];
        stream.read((char *)buffer, size);
        stream.close();

        *outSize = size;
        return buffer;
    }

    MonoAssembly *ScriptSystem::loadMonoAssembly(const std::filesystem::path &assemblyPath, bool loadPDB)
    {
        int32_t size = 0;
        char *buffer = readBytes(assemblyPath, &size);
        if (buffer == nullptr)
            return nullptr;

        MonoImageOpenStatus status;
        MonoImage *image = mono_image_open_from_data_full(buffer, size, true, &status, false);
        if (status != MONO_IMAGE_OK)
        {
            LOG_ERROR_CORE("Failed to load assembly: {}", assemblyPath.string());
            delete[] buffer;
            return nullptr;
        }

        // 加载PDB文件
        if (loadPDB)
        {
            std::filesystem::path pdbPath = assemblyPath;
            pdbPath.replace_extension(".pdb");

            if (std::filesystem::exists(pdbPath))
            {
                char *pdbFileData = readBytes(pdbPath, &size);
                mono_debug_open_image_from_memory(image, (const mono_byte *)(pdbFileData), size);
                LOG_DEBUG_CORE("Loaded PDB {}", pdbPath.string());
                delete[] pdbFileData;
            }
        }

        MonoAssembly *assembly = mono_assembly_load_from_full(image, assemblyPath.string().c_str(), &status, false);
        mono_image_close(image);
        delete[] buffer;
        if (status != MONO_IMAGE_OK)
        {
            LOG_ERROR_CORE("Failed to load assembly: {}", assemblyPath.string());
            return nullptr;
        }

        return assembly;
    }

    void ScriptSystem::printAssemblyTypes(MonoAssembly *assembly)
    {
        MonoImage *image = mono_assembly_get_image(assembly);
        if (image == nullptr)
        {
            LOG_ERROR_CORE("Failed to get image from assembly.");
            return;
        }

        const MonoTableInfo *typeDefinitionsTable = mono_image_get_table_info(image, MONO_TABLE_TYPEDEF);
        int32_t numTypes = mono_table_info_get_rows(typeDefinitionsTable);

        for (int32_t i = 0; i < numTypes; i++)
        {
            uint32_t cols[MONO_TYPEDEF_SIZE];
            mono_metadata_decode_row(typeDefinitionsTable, i, cols, MONO_TYPEDEF_SIZE);

            const char *nameSpace = mono_metadata_string_heap(image, cols[MONO_TYPEDEF_NAMESPACE]);
            const char *name = mono_metadata_string_heap(image, cols[MONO_TYPEDEF_NAME]);

            LOG_DEBUG_CORE("[ScriptSystem] Type: {}.{};", nameSpace, name);
        }
    }

    inline char *ScriptSystem::scriptFieldTypeToString(ScriptFieldType type)
    {
        switch (type)
        {
        case ScriptFieldType::Float:
            return "Single";
        case ScriptFieldType::Double:
            return "Double";
        case ScriptFieldType::Bool:
            return "Boolean";
        case ScriptFieldType::Char:
            return "Char";
        case ScriptFieldType::Byte:
            return "Byte";
        case ScriptFieldType::Short:
            return "Int16";
        case ScriptFieldType::Int:
            return "Int32";
        case ScriptFieldType::Long:
            return "Int64";
        case ScriptFieldType::UByte:
            return "UByte";
        case ScriptFieldType::UShort:
            return "UInt16";
        case ScriptFieldType::UInt:
            return "UInt32";
        case ScriptFieldType::ULong:
            return "UInt64";
        case ScriptFieldType::Vector2:
            return "Vector2";
        case ScriptFieldType::Vector3:
            return "Vector3";
        case ScriptFieldType::Vector4:
            return "Vector4";
        default:
            RM_ASSERT(false, "[ScriptSystem] Unknown field type.");
            break;
        }
        return "None";
    }

    inline ScriptFieldType ScriptSystem::stringToScriptFieldType(std::string_view typeStr)
    {
        auto it = s_ScriptFieldTypeMap.find(typeStr.data());
        if (it != s_ScriptFieldTypeMap.end())
        {
            return it->second;
        }
        return ScriptFieldType::Unknown;
    }
#pragma endregion
} // namespace RMEngine
