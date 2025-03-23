#pragma once

#include "resource/res_objects/objectRes.hpp"

#include <memory>
#include <string>
#include <unordered_map>
#include <entt/entt.hpp>

namespace RMEngine
{
    class GameObject;

    class LogicScene
    {
    public:
        explicit LogicScene(const std::string& name = "Untitled Scene");
        virtual ~LogicScene() = default;

        void init();
        void tick(float deltaTime);

        const std::string& getName() { return m_name; }
        entt::registry& getRegistry() { return m_registry; }

        // 测试用的临时场景
        void testSceneInit();

        // TODO：GameObject管理相关

    protected:
        void clear();

    private:
        std::string m_name;
        entt::registry m_registry;

        // TODO：管理 GO 的相关 map
        
    };
} // namespace RMEngine
