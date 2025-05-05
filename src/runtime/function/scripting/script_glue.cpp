#include "script_glue.hpp"
#include "core/base/macro.hpp"
#include "script_system.hpp"
#include "framework/object/object.hpp"
#include "framework/component/component.hpp"
#include "framework/scene/scene_manager.hpp"
#include "function/input/input_system.hpp"

#include "mono/metadata/object.h"
#include "mono/metadata/reflection.h"
#include <unordered_map>

namespace RMEngine
{
    static std::unordered_map<MonoType *, std::function<bool(Ptr<GameObject>)>> s_HasComponentFuncs;

// 向mono注册c++函数，
#define RM_ADD_INTERNAL_CALL(name) mono_add_internal_call("RMEngine.InternalCalls::" #name, name)

    static void NativeLog(MonoString *string, int parameter)
    {
        std::string str = ScriptSystem::monoStringToString(string);
        std::cout << str << ", " << parameter << std::endl;
    }

    static void NativeLogVectorNormalize(glm::vec3 *param, glm::vec3 *result)
    {
        *result = glm::normalize(*param);
        LOG_DEBUG_CORE("Vector Normalize - Input: x: {0}, y: {1}, z: {2} ; Result: x: {3}, y: {4}, z: {5}",
                   param->x, param->y, param->z, result->x, result->y, result->z);
    }

    static float NativeLogVectorDot(glm::vec3 *param, glm::vec3 *result)
    {
        LOG_DEBUG_CORE("Vector Dot: Input (x: {0}, y: {1}, z: {2}), Result (x: {3}, y: {4}, z: {5})",
                   param->x, param->y, param->z, result->x, result->y, result->z);
        return glm::dot(*param, *result);
    }

    static MonoObject *GetScriptClassInstance(ObjectId objId)
    {
        return ScriptSystem::getInstance().getMonoObject(objId);
    }

    static bool GameObject_HasComponent(MonoReflectionType *compType, ObjectId objId)
    {
        Ptr<GameObject> obj = SceneManager::getInstance().getCurrentScene()->getGameObjectById(objId);
        if (!obj)
        {
            return false;
        }

        MonoType *type = mono_reflection_type_get_type(compType);
        auto it = s_HasComponentFuncs.find(type);
        if (it != s_HasComponentFuncs.end())
        {
            return it->second(obj);
        }
        else
        {
            LOG_ERROR_CORE("Component type not found in cache: {0}", mono_type_get_name(type));
            return false;
        }
    }

    static uint32_t GameObject_FindGameObjectByName(MonoString *name)
    {
        // TODO: 等LogicScene完善了Go名到Go的映射关系后，直接调用
        return 0;
    }

    static void TransformComponent_GetPosition(ObjectId objId, float* x, float* y, float* z)
    {
        // glm::vec3 test = glm::vec3(1.0f, 2.0f, 3.0f);
        // *position = test;
        // LOG_DEBUG_CORE("TransformComponent_GetPosition - Position: x: {0}, y: {1}, z: {2}; with position point to {3}",
        //            position->x, position->y, position->z, (uint64_t)position);

        Ptr<GameObject> obj = SceneManager::getInstance().getCurrentScene()->getGameObjectById(objId);
        if (!obj)
        {
            *x = 0.0f;
            *y = 0.0f;
            *z = 0.0f;
        }

        auto &transform = obj->getComponent<TransformComponent>();
        *x = transform.position.x;
        *y = transform.position.y;
        *z = transform.position.z;
        LOG_DEBUG_CORE("TransformComponent_GetPosition - Object ID: {0}, Position: x: {1}, y: {2}, z: {3}",
             objId, *x, *y, *z);
    }

    static void TransformComponent_SetPosition(ObjectId objId, float x, float y, float z)
    {
        Ptr<GameObject> obj = SceneManager::getInstance().getCurrentScene()->getGameObjectById(objId);
        if (!obj)
        {
            return;
        }

        auto &transform = obj->getComponent<TransformComponent>();
        transform.position = glm::vec3(x, y, z);
        LOG_DEBUG_CORE("TransformComponent_SetPosition - Object ID: {0}, Position: x: {1}, y: {2}, z: {3}",
             objId, x, y, z);
    }

    // 输入系统相关
    static bool Input_IsKeyDown(KeyCode keyCode)
    {
        return InputSystem::getInstance().isKeyDown(keyCode);
    }
    static bool Input_IsKeyUp(KeyCode keyCode)
    {
        return InputSystem::getInstance().isKeyUp(keyCode);
    }

    // 参数包装器
    template <typename... Components>
    struct ComponentGroup
    {
    };
    // 注册组件相关函数
    using AllComponents = ComponentGroup<TransformComponent>;

    template <typename Component>
    static void registerComponent()
    {
        std::string_view typeName = typeid(Component).name();
        size_t pos = typeName.find_last_of(':');
        std::string_view structName = typeName.substr(pos + 1);
        std::string managedTypename = fmt::format("RMEngine.{}", structName);
        LOG_DEBUG_CORE("Registering component type: {}", managedTypename);

        MonoType *managedType = mono_reflection_type_from_name(managedTypename.data(), ScriptSystem::getInstance().getCoreAssemblyImage());
        if (!managedType)
        {
            LOG_ERROR_CORE("Could not find component type {}", managedTypename);
            return;
        }
        s_HasComponentFuncs[managedType] = [](Ptr<GameObject> obj)
        { return obj->hasComponent<Component>(); };
    }

    template <typename... Components>
    static void registerComponentGroup(ComponentGroup<Components...>)
    {
        // 左参数包展开
        (registerComponent<Components>(), ...);
    }

    void ScriptGlue::registerComponents()
    {
        registerComponentGroup(AllComponents{});
    }

    void ScriptGlue::registerFunctions()
    {
        RM_ADD_INTERNAL_CALL(NativeLog);
        RM_ADD_INTERNAL_CALL(NativeLogVectorNormalize);
        RM_ADD_INTERNAL_CALL(NativeLogVectorDot);

        RM_ADD_INTERNAL_CALL(GetScriptClassInstance);

        RM_ADD_INTERNAL_CALL(GameObject_HasComponent);
        RM_ADD_INTERNAL_CALL(GameObject_FindGameObjectByName);

        RM_ADD_INTERNAL_CALL(TransformComponent_GetPosition);
        RM_ADD_INTERNAL_CALL(TransformComponent_SetPosition);

        RM_ADD_INTERNAL_CALL(Input_IsKeyDown);
        RM_ADD_INTERNAL_CALL(Input_IsKeyUp);
    }

} // namespace RMEngine
