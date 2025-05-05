#pragma once
#include "core/base/ptr_macro.hpp"
#include "framework/object/object_id.hpp"
#include "framework/component/component.hpp"

#include <memory>
#include <string>
#include <unordered_map>
#include <entt/entt.hpp>
#include <filesystem>
#include <fstream>
#include <cereal/archives/json.hpp>

namespace RMEngine
{
    class GameObject;

    class LogicScene : public std::enable_shared_from_this<LogicScene>
    {
        friend class GameObject;

    public:
        explicit LogicScene(const std::string &name = "Untitled Scene");
        virtual ~LogicScene() = default;

        void init();
        void tick(float deltaTime);
        void clear();

        // 测试用的临时场景
        void testSceneInit();

        const std::string &getName() { return m_name; }
        void setName(const std::string &name) { m_name = name; }
        entt::registry &getRegistry() { return m_registry; }

        // GameObject管理相关
        Ptr<GameObject> getRootObject();
        void setSelectedObject(Ptr<GameObject> object);
        Ptr<GameObject> getSelectedObject();

        Ptr<GameObject> addGameObject(std::string name);
        void removeGameObject(ObjectId id);
        Ptr<GameObject> getGameObjectById(ObjectId id) const;
        // TODO：Go名字的相关管理后面再做
        // Ptr<GameObject> getGameObjectByName(const std::string& name) const;
        std::unordered_map<ObjectId, Ptr<GameObject>> &getGameObjects();
        Ptr<GameObject> addModel(const std::string &name, const std::string &modelPath);

        // 序列化和反序列化
        bool save(const std::filesystem::path &path) const;
        bool load(const std::filesystem::path &path);

    private:
        void initRootObject();
        void recoverFromRegistry();
        void recoverRootObjectFromRegistry();

        std::string m_name;
        entt::registry m_registry;
        Ptr<GameObject> m_rootObject = nullptr;
        Ptr<GameObject> m_selectedObject = nullptr;

        // GO管理相关
        std::unordered_map<ObjectId, Ptr<GameObject>> m_gameObjects;
    };
} // namespace RMEngine
