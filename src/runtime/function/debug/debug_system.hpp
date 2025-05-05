#pragma once
#include "core/base/macro.hpp"
#include "core/base/singleton_wrapper.hpp"

#include "glad/glad.h"

namespace RMEngine
{
    class DebugTool : public Singleton<DebugTool>
    {
    public:
        static uint32_t frameCount;
        static float deltaTime;    // 记录每一帧的时间差

        DebugTool() = default;
        ~DebugTool() = default;

        void init();
        void tick(float deltaTime);
        void clear();

        void updateFps();
        float getFps() const;

        // Opengl调试相关
        void checkOpenglError();
        void static APIENTRY openglMessageCallback(
            GLenum source,
            GLenum type,
            GLuint id,
            GLenum severity,
            GLsizei length,
            const GLchar* message,
            const void* userParam);

    private:
        float elapsedTime;          // 记录每一秒的时间差
        uint32_t m_frameCount = 0;  // 记录每一秒的帧数
        float m_fps = 0;            // 记录每一秒的帧数
    };
} // namespace RMEngine
