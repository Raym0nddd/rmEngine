#include "debug_system.hpp"
#include "function/window/window_system.hpp"

namespace RMEngine
{
    uint32_t DebugTool::frameCount = 0;

    void DebugTool::init(){}
    void DebugTool::clear(){}
    void DebugTool::tick(float deltaTime)
    {
        elapsedTime += deltaTime;
        m_frameCount++;
        frameCount++;
    }
    float DebugTool::getFps() const
    {
        return m_fps;
    }
    void DebugTool::updateFps()
    {
        if (elapsedTime >= 1.0f)
        {
            m_fps = m_frameCount / elapsedTime;
            m_frameCount = 0;
            elapsedTime = 0.0f;
        }

        std::string title = "RMEngine DEMO - FPS: " + std::to_string(m_fps);
        WindowSystem::getInstance().setTitle(title.c_str());
    }
} // namespace RMEngine