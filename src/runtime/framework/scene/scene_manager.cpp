#include "scene_manager.hpp"
#include "core/base/marco.hpp"

namespace RMEngine
{
    void SceneManager::init()
    {
        m_currentScene = std::make_shared<LogicScene>("Test Scene");
        m_currentScene->init();
        LOG_DEBUG_CORE("SceneManager init success!");
    }

    void SceneManager::tick(float deltaTime)
    {
        m_currentScene->tick(deltaTime);
    }

    std::shared_ptr<LogicScene> SceneManager::getCurrentScene()
    {
        return m_currentScene;
    }

    std::shared_ptr<LogicScene> SceneManager::getScene(const std::string& name)
    {
        if (m_scenes.find(name) != m_scenes.end())
        {
            return m_scenes[name];
        }
        return nullptr;
    }    
} // namespace RMEngine
