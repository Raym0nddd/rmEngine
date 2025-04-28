#include "editor.hpp"
#include "function/window/window_system.hpp"
#include "function/debug/debug_system.hpp"

namespace RMEngine
{
    void Editor::init(Ptr<Engine> engine)
    {
        m_engine = engine;
        // 先初始化引擎，再初始化EditorUI
        m_editorUI.init();
    }

    void Editor::run()
    {
        m_isRunning = true;
        auto& windowSystem = WindowSystem::getInstance();
        float deltaTime = 0.0f, lastTime = 0.0f, currentTime = 0.0f;
        DebugTool::getInstance().init();

        while (m_isRunning)
        {
            // 处理输入事件
            windowSystem.pollEvents();

            // 获取时间差
            currentTime = windowSystem.getTime();
            deltaTime = currentTime - lastTime;
            lastTime = currentTime;

            // 刷新窗口标题为fps
            DebugTool::getInstance().tick(deltaTime);
            DebugTool::getInstance().updateFps();

            m_editorUI.pretick(deltaTime);
            m_engine->tick(deltaTime);
            m_editorUI.tick(deltaTime);
            m_editorUI.present();

            WindowSystem::getInstance().swapBuffers();

            // TODO: 这里需要改成一个更好的退出逻辑
            m_isRunning = !WindowSystem::getInstance().shouldClose();
        }
    }

    void Editor::shutdown()
    {
        
    }

    void Editor::clear()
    {
        m_editorUI.clear();
    }
} // namespace RMEngine
