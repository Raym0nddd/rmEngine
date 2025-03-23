#pragma once
#include "core/base/singleton_wrapper.hpp"
#include "logic_scene.hpp"


namespace RMEngine
{
    class SceneManager : public Singleton<SceneManager>
    {
    public:
        SceneManager() = default;
        ~SceneManager() = default;

        void init();
        void tick(float deltaTime);

        std::shared_ptr<LogicScene> getCurrentScene();
        std::shared_ptr<LogicScene> getScene(const std::string& name);
    private:
        std::shared_ptr<LogicScene> m_currentScene = nullptr;
        std::unordered_map<std::string, std::shared_ptr<LogicScene>> m_scenes;
    };
} // namespace RMEngine
