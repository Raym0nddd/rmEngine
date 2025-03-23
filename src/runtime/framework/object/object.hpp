#pragma once

#include "core/base/marco.hpp"
#include "../component/component.hpp"
#include "framework/scene/logic_scene.hpp"

#include <string>
#include <vector>
#include <atomic>
#include <limits>
#include <memory>
#include <entt/entt.hpp>
#include <cassert>

namespace RMEngine
{
#pragma region GameObject ID Allocator相关
    using ObjectId = std::size_t;
    constexpr ObjectId INVALID_GOBJECT_ID = std::numeric_limits<std::size_t>::max();

    class ObjectIDAllocator
    {
    public:
        static ObjectId alloc();

    private:
        static std::atomic<ObjectId> m_next_id;
    };
#pragma endregion

    class GameObject
    {
    public:
        GameObject() = default;
        GameObject(entt::entity handler, const LogicScene& scene) : m_enttHandler(handler), m_logicScene(scene) {}
        GameObject(const GameObject&) = default;
        
        template<typename T>
        bool hasComponent()
        {
            return m_logicScene.m_registry.any_of<T>(m_enttHandler);
        }
        
        template<typename T, typename... Args>
        T& addComponent(Args&&... args)
        {
            RM_ASSERT(!hasComponent<T>(), "[GameObject] 不能为GO添加重复组件!");
            T& component = m_logicScene.m_registry.emplace<T>(m_enttHandler, std::forward<Args>agrs...);
            
            // 缺一个组件Action的相关回调
            
            return component;
        }

        template<typename T, typename... Args>
        T& addOrReplaceComponent(Args&&... args)
        {
            T& component = m_logicScene.m_registry.emplace_or_replace<T>(m_enttHandler, std::forward<Args>(args)...);
            
            return component; 
        }

        template<typename T, typename... Args>
        void removeComponent()
        {
            RM_ASSERT(hasComponent<T>(), "[GameObject] 不能删除GO不存在的组件!");

            m_logicScene.m_registry.
        }

        template<typename T>
        T& getComponent()
        {
            RM_ASSERT(hasComponent<T>(), "[GameObject] 不能获取GO不存在的组件!");

            return m_logicScene.m_registry.get<T>(m_enttHandler);
        }

        operator bool() const { return m_enttHandler != entt::null; }

        operator entt::entity() const { return m_enttHandler; }

    protected:
        entt::entity m_enttHandler {entt::null};
        const LogicScene& m_logicScene;

        // std::vector<uint32_t> m_components;
    };

} // namespace RMEngine