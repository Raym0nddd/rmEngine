#pragma once
#include "core/base/singleton_wrapper.hpp"
#include "core/base/ptr_macro.hpp"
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

        Ptr<LogicScene> getCurrentScene();
        Ptr<LogicScene> getScene(const std::string& name);

        void loadScene(const std::string& name);
        void saveScene(const std::string& name);

    private:
        Ptr<LogicScene> m_currentScene = nullptr;
        std::unordered_map<std::string, Ptr<LogicScene>> m_scenes;
    };
} // namespace RMEngine
