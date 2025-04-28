#pragma once
#include "core/base/ptr_macro.hpp"
#include "framework/object/object_id.hpp"

#include <memory>
#include <string>
#include <unordered_map>
#include <entt/entt.hpp>

namespace RMEngine
{
    class GameObject;

    class LogicScene : public std::enable_shared_from_this<LogicScene>
    {
    friend class GameObject;

    public:
        explicit LogicScene(const std::string& name = "Untitled Scene");
        virtual ~LogicScene() = default;

        void init();
        void tick(float deltaTime);

        // 测试用的临时场景
        void testSceneInit();

        const std::string& getName() { return m_name; }
        entt::registry& getRegistry() { return m_registry; }

        // GameObject管理相关
        Ptr<GameObject> getRootObject();
        void setSelectedObject(Ptr<GameObject> object);
        Ptr<GameObject> getSelectedObject();

        Ptr<GameObject> addGameObject(std::string name);
        void removeGameObject(ObjectId id);
        Ptr<GameObject> getGameObjectById(ObjectId id) const;
        // TODO：Go名字的相关管理后面再做
        // Ptr<GameObject> getGameObjectByName(const std::string& name) const;
        std::unordered_map<ObjectId, Ptr<GameObject>>& getGameObjects();

        Ptr<GameObject> addModel(const std::string& name, const std::string& modelPath);

    protected:
        void initRootObject();
        void clear();

    private:
        std::string m_name;
        entt::registry m_registry;
        Ptr<GameObject> m_rootObject = nullptr;
        Ptr<GameObject> m_selectedObject = nullptr;

        // GO管理相关
        std::unordered_map<ObjectId, Ptr<GameObject>> m_gameObjects;
        
    };
} // namespace RMEngine
