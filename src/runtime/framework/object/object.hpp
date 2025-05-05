#pragma once
#include "object_id.hpp"
#include "core/base/macro.hpp"
#include "framework/component/component.hpp"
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
    class GameObject
    {
    friend class LogicScene;

    public:
        GameObject(entt::entity handler, Ptr<LogicScene> scene) : m_enttHandler(handler), m_logicScene(scene) {}
        GameObject() = delete;
        GameObject(const GameObject &) = delete;

        // 基本信息
        ObjectId getId();
        std::string getName();
        void setName(const std::string &name);
        bool isEnabled();
        bool isEnabledSelf();
        void setEnabled(bool enabled);
        void setEnabledHierarchy(bool enabled);

        // SceneGraph相关
        void setParent(ObjectId parentId);
        Ptr<GameObject> getParant();
        std::vector<Ptr<GameObject>> getChildren();
        void addChild(Ptr<GameObject>);
        void removeChild(Ptr<GameObject>);

        // Editor相关
        bool isSelected();
        void setSelected(bool);

        // transform相关
        void setPosition(const glm::vec3 &position);
        glm::vec3 getPosition();
        void setRotationEuler(const glm::vec3 &rotation);
        glm::vec3 getRotationEuler();
        void setScale(const glm::vec3 &scale);
        glm::vec3 getScale();

        // 获得所有组件的组件信息
        std::vector<entt::type_info> &getComponents();

        operator bool() const { return m_enttHandler != entt::null; }
        operator entt::entity() const { return m_enttHandler; }

#pragma region 组件相关
        template <typename T>
        bool hasComponent()
        {
            return m_logicScene->m_registry.any_of<T>(m_enttHandler);
        }

        template <typename T, typename... Args>
        T &addComponent(Args &&...args)
        {
            RM_ASSERT(!hasComponent<T>(), "[GameObject] cannot add component that already exists!");
            T &component = m_logicScene->m_registry.emplace<T>(m_enttHandler, std::forward<Args>(args)...);
            m_components.push_back(entt::type_id<T>());

            return component;
        }

        template <typename T, typename... Args>
        T &addOrReplaceComponent(Args &&...args)
        {
            T &component = m_logicScene->m_registry.emplace_or_replace<T>(m_enttHandler, std::forward<Args>(args)...);
            if (std::find(m_components.begin(), m_components.end(), entt::type_id<T>()) == m_components.end())
            {
                m_components.push_back(entt::type_id<T>());
            }

            return component;
        }

        template <typename T, typename... Args>
        void removeComponent()
        {
            RM_ASSERT(hasComponent<T>(), "[GameObject] 不能删除GO不存在的组件!");
            m_components.erase(std::remove(m_components.begin(), m_components.end(), entt::type_id<T>()), m_components.end());

            m_logicScene->m_registry.remove<T>(m_enttHandler);
        }

        template <typename T>
        T &getComponent()
        {
            RM_ASSERT(hasComponent<T>(), "[GameObject] 不能获取GO不存在的组件!");

            return m_logicScene->m_registry.get<T>(m_enttHandler);
        }
#pragma endregion

    protected:
        entt::entity m_enttHandler{ entt::null };
        Ptr<LogicScene> m_logicScene = nullptr;

        // 缓存所有的组件信息
        std::vector<entt::type_info> m_components;

        // Editor Only，后续可以放到Component中
        bool m_isSelected = false;
    };

} // namespace RMEngine