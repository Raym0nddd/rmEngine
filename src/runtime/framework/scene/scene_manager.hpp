#pragma once
#include "core/base/singleton_wrapper.hpp"
#include "core/base/ptr_macro.hpp"
#include "logic_scene.hpp"

#include <filesystem>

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

        bool saveScene(const std::filesystem::path&);
        bool loadScene(const std::filesystem::path&);

        bool isPlayMode() const;
        void setPlayMode(bool);

    private:
        Ptr<LogicScene> m_currentScene = nullptr;
        // 目前仅支持单场景加载，因此map无用
        std::unordered_map<std::string, Ptr<LogicScene>> m_scenes;

        bool m_isPlayMode = false;
    };
} // namespace RMEngine
