#include "engine.hpp"
#include "function/render/render_system.hpp"
#include "function/window/window_system.hpp"
#include "framework/scene/scene_manager.hpp"
#include "function/debug/debug_system.hpp"
#include "function/scripting/script_system.hpp"

namespace RMEngine
{
    void Engine::init(uint32_t screenWidth, uint32_t screenHeight)
    {
        WindowSystemInitInfo initInfo =
        {
            screenWidth,                    // width
            screenHeight,                   // height
            "RMEngine DEMO",                // window title
            false                           // fullscreen
        };
        // 初始化各个基本系统（除了Log和Event系统等常驻系统）
        WindowSystem::getInstance().init(initInfo);
        RenderSystem::getInstance().init(screenWidth, screenHeight);
        SceneManager::getInstance().init();
        ScriptSystem::getInstance().init();
    }

    void Engine::tick(float deltaTime)
    {
        // 更新各个系统
        SceneManager::getInstance().tick(deltaTime);
        RenderSystem::getInstance().tick(deltaTime);
        ScriptSystem::getInstance().tick(deltaTime);
    }
} // namespace RMEngine