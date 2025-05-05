#include "window_system.hpp"
#include "function/debug/debug_system.hpp"

namespace RMEngine
{
    WindowSystem::~WindowSystem()
    {
        glfwDestroyWindow(m_window);
        glfwTerminate();
    }

    void WindowSystem::init(WindowSystemInitInfo init_info)
    {
        // 初始化 glfw 对象
        if (!glfwInit())
        {
            LOG_ERROR_CORE("Fail to init GLFW!");
        }

        m_width = init_info.width;
        m_height = init_info.height;

        glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4); // 设置窗口使用的OpenGL版本
        glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 5);
        glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE); // 使用核心Opengl设置
        glfwWindowHint(GLFW_OPENGL_DEBUG_CONTEXT, true);               // 开启Opengl调试上下文（Release时关闭）
        // glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
        // 如有需要，可以在下面添加更多的 WindowHint
        LOG_DEBUG_CORE("Create window with width: {0}, height: {1}", m_width, m_height);

        m_window = glfwCreateWindow(m_width, m_height, init_info.title, nullptr, nullptr);
        if (!m_window)
        {
            LOG_ERROR_CORE("Fail to create GLFW window!");
            glfwTerminate();
            return;
        }

        // 向glfw注册回调
        glfwSetWindowUserPointer(m_window, this); // 先注册自定义结构体，否则后续注册无法访问WindowSystem
        glfwSetKeyCallback(m_window, keyCallback_glfw);
        glfwSetMouseButtonCallback(m_window, mouseButtonCallback_glfw);
        glfwSetCursorPosCallback(m_window, cursorPosCallback_glfw);
        glfwSetScrollCallback(m_window, onScrollCallback_glfw);

        // 目前先捕获鼠标，后续写UI的时候再改为RAW模式
        glfwSetInputMode(m_window, GLFW_RAW_MOUSE_MOTION, GLFW_FALSE);
        // glfwSetInputMode(m_window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

        // 先设置为当前窗口为OpenGL上下文，后续有UI和多窗口时再完善
        glfwMakeContextCurrent(m_window);
    }

    void WindowSystem::pollEvents() const
    {
        // 对glfw事件回调的封装
        glfwPollEvents();
    }
    bool WindowSystem::shouldClose() const
    {
        return glfwWindowShouldClose(m_window);
    }
    void WindowSystem::swapBuffers()
    {
        glfwSwapBuffers(m_window);
    }

    void WindowSystem::setTitle(const char *title)
    {
        glfwSetWindowTitle(m_window, title);
    }

    HWND WindowSystem::getWindowNativeHandle() const
    {
        return glfwGetWin32Window(m_window);
    }

    GLFWwindow *WindowSystem::getWindow() const
    {
        return m_window;
    }

    double WindowSystem::getTime()
    {
        return glfwGetTime();
    }

    std::array<int, 2> WindowSystem::getWindowSize() const
    {
        return std::array<int, 2>({m_width, m_height});
    }

    void WindowSystem::setFocusMode(bool value)
    {
        LOG_DEBUG_CORE("WindowSystem: frame_id: {}; Set Focus Mode: {}", DebugTool::frameCount, value);
        // 设置是否捕获鼠标
        m_is_focus_mode = value;
        glfwSetInputMode(m_window, GLFW_CURSOR, m_is_focus_mode ? GLFW_CURSOR_DISABLED : GLFW_CURSOR_NORMAL);
    }

} // namespace RMEngine
