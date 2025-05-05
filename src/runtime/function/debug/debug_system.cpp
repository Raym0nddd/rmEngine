#include "debug_system.hpp"
#include "function/window/window_system.hpp"

namespace RMEngine
{
    uint32_t DebugTool::frameCount = 0;

    void DebugTool::init() {}
    void DebugTool::clear() {}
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

    void DebugTool::checkOpenglError()
    {
        GLenum errorCode;
        while ((errorCode = glGetError()) != GL_NO_ERROR)
        {
            std::string error;
            switch (errorCode)
            {
            case GL_INVALID_ENUM:
                error = "GL_INVALID_ENUM";
                break;
            case GL_INVALID_VALUE:
                error = "GL_INVALID_VALUE";
                break;
            case GL_INVALID_OPERATION:
                error = "GL_INVALID_OPERATION";
                break;
            case GL_STACK_OVERFLOW:
                error = "GL_STACK_OVERFLOW";
                break;
            case GL_STACK_UNDERFLOW:
                error = "GL_STACK_UNDERFLOW";
                break;
            case GL_OUT_OF_MEMORY:
                error = "GL_OUT_OF_MEMORY";
                break;
            case GL_INVALID_FRAMEBUFFER_OPERATION:
                error = "GL_INVALID_FRAMEBUFFER_OPERATION";
                break;
            default:
                error = "Unknown Error";
                break;
            }
            LOG_ERROR_CORE("frame: {0} Opengl Error: {1}", m_frameCount, error);
        }
    }

    void DebugTool::openglMessageCallback(
        GLenum source,
        GLenum type,
        GLuint id,
        GLenum severity,
        GLsizei length,
        const GLchar *message,
        const void *userParam)
    {
        if (severity == GL_DEBUG_SEVERITY_NOTIFICATION)
            return;

        std::string sourceStr, typeStr, severityStr;
        switch (source)
        {
        case GL_DEBUG_SOURCE_API:
            sourceStr = "API";
            break;
        case GL_DEBUG_SOURCE_WINDOW_SYSTEM:
            sourceStr = "Window System";
            break;
        case GL_DEBUG_SOURCE_SHADER_COMPILER:
            sourceStr = "Shader Compiler";
            break;
        case GL_DEBUG_SOURCE_THIRD_PARTY:
            sourceStr = "Third Party";
            break;
        case GL_DEBUG_SOURCE_APPLICATION:
            sourceStr = "Application";
            break;
        default:
            sourceStr = "Other";
            break;
        }

        switch (type)
        {
        case GL_DEBUG_TYPE_ERROR:
            typeStr = "Error";
            break;
        case GL_DEBUG_TYPE_DEPRECATED_BEHAVIOR:
            typeStr = "Deprecated Behavior";
            break;
        case GL_DEBUG_TYPE_UNDEFINED_BEHAVIOR:
            typeStr = "Undefined Behavior";
            break;
        case GL_DEBUG_TYPE_PORTABILITY:
            typeStr = "Portability";
            break;
        case GL_DEBUG_TYPE_PERFORMANCE:
            typeStr = "Performance";
            break;
        default:
            typeStr = "Other";
            break;
        }

        switch (severity)
        {
        case GL_DEBUG_SEVERITY_HIGH:
            severityStr = "High Severity";
            break;
        case GL_DEBUG_SEVERITY_MEDIUM:
            severityStr = "Medium Severity";
            break;
        case GL_DEBUG_SEVERITY_LOW:
            severityStr = "Low Severity";
            break;
        default:
            severityStr = "Other Severity";
            break;
        }

        LOG_ERROR_CORE("Opengl Debug Message: {0}, {1}, {2}, {3}, {4}", sourceStr, typeStr, severityStr, id, message);
    }

} // namespace RMEngine