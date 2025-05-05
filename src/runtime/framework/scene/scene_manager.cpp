#include "scene_manager.hpp"
#include "core/base/macro.hpp"
#include "resource/asset_manager.hpp"
#include "function/scripting/script_system.hpp"

#include <fstream>
#include <cereal/cereal.hpp>
#include <cereal/archives/json.hpp>

namespace RMEngine
{
    void SceneManager::init()
    {
        m_currentScene = std::make_shared<LogicScene>("Test Scene");
        m_currentScene->init();
        m_scenes[m_currentScene->getName()] = m_currentScene;
        LOG_DEBUG_CORE("SceneManager init success!");
    }

    void SceneManager::tick(float deltaTime)
    {
        m_currentScene->tick(deltaTime);
    }

    Ptr<LogicScene> SceneManager::getCurrentScene()
    {
        return m_currentScene;
    }

    Ptr<LogicScene> SceneManager::getScene(const std::string &name)
    {
        if (m_scenes.find(name) != m_scenes.end())
        {
            return m_scenes[name];
        }
        return nullptr;
    }

    bool SceneManager::loadScene(const std::filesystem::path &path)
    {
        // 从JSON读取序列化文件，并创建对应的Scene对象
        if(m_currentScene != nullptr)
        {
            m_currentScene->clear();
            m_scenes.erase(m_currentScene->getName());
        }

        m_currentScene = std::make_shared<LogicScene>();
        if(!m_currentScene->load(path))
        {
            LOG_ERROR_CORE("Failed to load scene from {0}", path.string());
            return false;
        }

        // 注册到场景管理器
        m_scenes[m_currentScene->getName()] = m_currentScene;
        LOG_DEBUG_CORE("Scene {0} loaded successfully from {1}!", m_currentScene->getName(), path.string());
        return true;
    }

    bool SceneManager::saveScene(const std::filesystem::path &path)
    {
        // 保存当前场景到指定路径
        if (m_currentScene == nullptr)
        {
            LOG_ERROR_CORE("No current scene to save!");
            return false;
        }

        if(!m_currentScene->save(path))
        {
            LOG_ERROR_CORE("Failed to save scene {0} to {1}", m_currentScene->getName(), path.string());
            return false;
        }

        LOG_DEBUG_CORE("Scene {0} saved successfully to {1}!", m_currentScene->getName(), path.string());
        return true;
    }

    bool SceneManager::isPlayMode() const
    {
        return m_isPlayMode;
    }
    void SceneManager::setPlayMode(bool currentMode)
    {
        // TODO: 目前进入PlayMode的逻辑放在这里，后续使用事件系统？
        m_isPlayMode = currentMode;
        if (m_isPlayMode)
        {
            LOG_DEBUG_CORE("Play mode enabled!");
            ScriptSystem::getInstance().onPlayModeEnter();
        }
        else
        {
            LOG_DEBUG_CORE("Play mode disabled!");
            ScriptSystem::getInstance().onPlayModeStop();
        }
    }

} // namespace RMEngine
