#include "object.hpp"
#include "core/base/macro.hpp"

namespace RMEngine
{
    std::atomic<ObjectId> ObjectIDAllocator::m_next_id = 0;
    ObjectId ObjectIDAllocator::alloc()
    {
        ObjectId new_object_id = m_next_id.load();
        m_next_id.fetch_add(1);
        if(new_object_id >= INVALID_GOBJECT_ID)
        {
            LOG_ERROR_CORE("GameObject ID is out of MAX range!");
        }
        return new_object_id;
    };

    std::string GameObject::getName()
    {
        if(!hasComponent<GameObjectBaseComponent>())
        {
            LOG_ERROR_CORE("GameObject missing base component!");
            return "Unnamed";
        }

        return getComponent<GameObjectBaseComponent>().name;
    }
    void GameObject::setName(const std::string &name)
    {
        if(!hasComponent<GameObjectBaseComponent>())
        {
            LOG_ERROR_CORE("GameObject missing base component!");
            return;
        }

        getComponent<GameObjectBaseComponent>().name = name;
    }
    ObjectId GameObject::getId()
    {
        if(!hasComponent<GameObjectBaseComponent>())
        {
            LOG_ERROR_CORE("GameObject missing base component!");
            return INVALID_GOBJECT_ID;
        }

        return getComponent<GameObjectBaseComponent>().id;
    }

    bool GameObject::isEnabled()
    {
        if(!hasComponent<GameObjectBaseComponent>())
        {
            LOG_ERROR_CORE("GameObject missing base component!");
            return false;
        }

        auto &baseComponent = getComponent<GameObjectBaseComponent>();
        return baseComponent.isEnabledSelf && baseComponent.isEnableHierarchy;
    }
    bool GameObject::isEnabledSelf()
    {
        if(!hasComponent<GameObjectBaseComponent>())
        {
            LOG_ERROR_CORE("GameObject missing base component!");
            return false;
        }

        return getComponent<GameObjectBaseComponent>().isEnabledSelf;
    }
    void GameObject::setEnabled(bool enabled)
    {
        if(!hasComponent<GameObjectBaseComponent>())
        {
            LOG_ERROR_CORE("GameObject missing base component!");
            return;
        }

        auto &baseComponent = getComponent<GameObjectBaseComponent>();
        baseComponent.isEnabledSelf = enabled;
        if(baseComponent.isEnableHierarchy)
        {
            auto children = getChildren();
            for(auto child : children)
            {
                child->setEnabledHierarchy(enabled);
            }
        }
    }
    void GameObject::setEnabledHierarchy(bool enabled)
    {
        if(!hasComponent<GameObjectBaseComponent>())
        {
            LOG_ERROR_CORE("GameObject missing base component!");
            return;
        }

        auto &baseComponent = getComponent<GameObjectBaseComponent>();
        bool preEnableHierarchy = baseComponent.isEnableHierarchy;
        baseComponent.isEnableHierarchy = enabled;
        if(preEnableHierarchy)
        {
            auto children = getChildren();
            for(auto child : children)
            {
                child->setEnabledHierarchy(enabled);
            }
        }
    }

    bool GameObject::isSelected()
    {
        return m_isSelected;
    }
    void GameObject::setSelected(bool selected)
    {
        m_isSelected = selected;

    }

    void GameObject::setParent(ObjectId parentId)
    {
        if(!hasComponent<SceneGraphComponent>())
        {
            LOG_ERROR_CORE("GameObject missing scene graph component!");
            return;
        }

        auto &sceneGraph = getComponent<SceneGraphComponent>();
        sceneGraph.parent = parentId;
    }
    Ptr<GameObject> GameObject::getParant()
    {
        if(!hasComponent<SceneGraphComponent>())
        {
            LOG_ERROR_CORE("GameObject missing scene graph component!");
            return nullptr;
        }

        // TODO：目前Scene还没有GO的管理，之后会改为直接返回GO
        ObjectId parentId = getComponent<SceneGraphComponent>().parent;
        return m_logicScene->getGameObjectById(parentId);
    }
    std::vector<Ptr<GameObject>> GameObject::getChildren()
    {
        if(!hasComponent<SceneGraphComponent>())
        {
            LOG_ERROR_CORE("GameObject missing scene graph component!");
            return std::vector<Ptr<GameObject>>();
        }

        auto childrenIds = getComponent<SceneGraphComponent>().children;
        std::vector<Ptr<GameObject>> children;
        for(auto childId : childrenIds)
        {
            auto child = m_logicScene->getGameObjectById(childId);
            if(child != nullptr)
            {
                children.push_back(child);
            }
        }
        return std::move(children);
    }
    void GameObject::addChild(Ptr<GameObject> child)
    {
        if(!hasComponent<SceneGraphComponent>())
        {
            LOG_ERROR_CORE("GameObject missing scene graph component!");
            return;
        }

        auto &sceneGraph = getComponent<SceneGraphComponent>();
        auto childrenIds = sceneGraph.children;
        if(std::find(childrenIds.begin(), childrenIds.end(), child->getId()) != childrenIds.end())
        {
            LOG_ERROR_CORE("GameObject已经是子对象！");
            return;
        }
        
        sceneGraph.children.push_back(child->getId());
    }
    void GameObject::removeChild(Ptr<GameObject> child)
    {
        if(!hasComponent<SceneGraphComponent>())
        {
            LOG_ERROR_CORE("GameObject missing scene graph component!");
            return;
        }

        auto &sceneGraph = getComponent<SceneGraphComponent>();
        auto it = std::find(sceneGraph.children.begin(), sceneGraph.children.end(), child->getId());
        if (it != sceneGraph.children.end())
        {
            sceneGraph.children.erase(it);
        }
    }

    void GameObject::setPosition(const glm::vec3 &position)
    {
        if(!hasComponent<TransformComponent>())
        {
            LOG_ERROR_CORE("GameObject missing transform component!");
            return;
        }

        getComponent<TransformComponent>().position = position;
    }
    glm::vec3 GameObject::getPosition()
    {
        if(!hasComponent<TransformComponent>())
        {
            LOG_ERROR_CORE("GameObject missing transform component!");
            return glm::vec3(0.0f);
        }

        return getComponent<TransformComponent>().position;
    }
    void GameObject::setRotationEuler(const glm::vec3 &rotationEuler)
    {
        if(!hasComponent<TransformComponent>())
        {
            LOG_ERROR_CORE("GameObject missing transform component!");
            return;
        }

        getComponent<TransformComponent>().setRotationEuler(rotationEuler);
    }
    glm::vec3 GameObject::getRotationEuler()
    {
        if(!hasComponent<TransformComponent>())
        {
            LOG_ERROR_CORE("GameObject missing transform component!");
            return glm::vec3(0.0f);
        }

        return getComponent<TransformComponent>().getRotationEuler();
    }
    void GameObject::setScale(const glm::vec3 &scale)
    {
        if(!hasComponent<TransformComponent>())
        {
            LOG_ERROR_CORE("GameObject missing transform component!");
            return;
        }

        getComponent<TransformComponent>().scale = scale;
    }
    glm::vec3 GameObject::getScale()
    {
        if(!hasComponent<TransformComponent>())
        {
            LOG_ERROR_CORE("GameObject missing transform component!");
            return glm::vec3(0.0f);
        }

        return getComponent<TransformComponent>().scale;
    }

    std::vector<entt::type_info> &GameObject::getComponents()
    {
        return m_components;
    }

} // namespace RMEngine
