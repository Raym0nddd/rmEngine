#pragma once
#include "core/base/macro.hpp"
#include "core/base/singleton_wrapper.hpp"

#include <GLFW/glfw3.h>
#define GLFW_EXPOSE_NATIVE_WIN32
#include <GLFW/glfw3native.h>
#include <array>
#include <functional>


namespace RMEngine
{
    // 创建Window System的句柄
    struct WindowSystemInitInfo
    {
        uint32_t width = 800;
        uint32_t height = 800;
        const char *title = "RM Engine";
        bool is_fullscreen = false;
    };

    class WindowSystem : public Singleton<WindowSystem>
    {
    public:
        WindowSystem() = default;
        ~WindowSystem();

        void init(WindowSystemInitInfo);
        void pollEvents() const;
        bool shouldClose() const;
        void swapBuffers();
        void setTitle(const char *title);
        double getTime();
        HWND getWindowNativeHandle() const;
        GLFWwindow *getWindow() const;
        std::array<int, 2> getWindowSize() const;

        // 回调队列的函数接口定义（目前先定义一些常用的，后面有需要再这里添加）
        // TODO：改成使用using
        typedef std::function<void(int, int)> onResizeCallback;
        typedef std::function<void(int, int, int, int)> onKeyCallback;
        typedef std::function<void(int, int, int)> onMouseButtonCallback;
        typedef std::function<void(double, double)> onCursorPosCallback;
        typedef std::function<void(double, double)> onScrollCallback;

        // 对引擎内部其它代码提供的Input回调注册
        void registerOnResizeCallback(onResizeCallback cb)
        {
            m_onResizeCallbacks.push_back(cb);
        }
        void registerOnKeyCallback(onKeyCallback cb)
        {
            m_onKeyCallbacks.push_back(cb);
        }
        void registerOnMouseButtonCallback(onMouseButtonCallback cb)
        {
            m_onMouseButtonCallbacks.push_back(cb);
        }
        void registerOnCursorPosCallback(onCursorPosCallback cb)
        {
            m_onCursorPosCallbacks.push_back(cb);
        }
        void registerOnScrollCallback(onScrollCallback cb)
        {
            m_onScrollCallbacks.push_back(cb);
        }


        // 一些封装的工具函数
        bool isMouseButtonDown(int button) const
        {
            if (button < GLFW_MOUSE_BUTTON_1 && button > GLFW_MOUSE_BUTTON_LAST)
            {
                LOG_WARN_CORE("getting invalid button action");
                return false;
            }
            return glfwGetMouseButton(m_window, button);
        }
        bool isFocusMode() const
        {
            return m_is_focus_mode;
        }
        void setFocusMode(bool);

    protected:
        // 用来传递给GLFW的静态回调
        static void onResizeCallback_glfw(GLFWwindow *window, int width, int height)
        {
            WindowSystem *app = (WindowSystem *)glfwGetWindowUserPointer(window);
            if (app)
            {
                app->onResize(width, height);
            }
        };
        static void keyCallback_glfw(GLFWwindow *window, int key, int scancode, int action, int mods)
        {
            WindowSystem *app = (WindowSystem *)glfwGetWindowUserPointer(window);
            if (app)
            {
                app->onKey(key, scancode, action, mods);
            }
        };
        static void mouseButtonCallback_glfw(GLFWwindow *window, int button, int action, int mods)
        {
            WindowSystem *app = (WindowSystem *)glfwGetWindowUserPointer(window);
            if (app)
            {
                app->onMouseButton(button, action, mods);
            }
        };
        static void cursorPosCallback_glfw(GLFWwindow *window, double xPos, double yPos)
        {
            WindowSystem *app = (WindowSystem *)glfwGetWindowUserPointer(window);
            if (app)
            {
                app->onCursorPos(xPos, yPos);
            }
        };
        static void onScrollCallback_glfw(GLFWwindow *window, double xOffset, double yOffset)
        {
            WindowSystem *app = (WindowSystem *)glfwGetWindowUserPointer(window);
            if (app)
            {
                app->onScroll(xOffset, yOffset);
            }
        };

        // WindowSystem自己封装的回调函数（有需要同样可以在这里进行添加）
        void onResize(int width, int height)
        {
            m_width = width;
            m_height = height;
            for (auto &func : m_onResizeCallbacks)
            {
                func(width, height);
            }
        }
        void onKey(int key, int scancode, int action, int mods)
        {
            for (auto &func : m_onKeyCallbacks)
            {
                func(key, scancode, action, mods);
            }
        }
        void onMouseButton(int button, int action, int mods)
        {
            for (auto &func : m_onMouseButtonCallbacks)
            {
                func(button, action, mods);
            }
        }
        void onCursorPos(double xPos, double yPos)
        {
            for (auto &func : m_onCursorPosCallbacks)
            {
                func(xPos, yPos);
            }
        }
        void onScroll(double xOffset, double yOffset)
        {
            for (auto &func : m_onScrollCallbacks)
            {
                func(xOffset, yOffset);
            }
        }

    private:
        GLFWwindow *m_window = nullptr;
        int m_width = 800;
        int m_height = 800;
        bool m_is_focus_mode = false;

        // 回调队列（若有需要在此处添加其它窗口 Input 事件）
        std::vector<onResizeCallback> m_onResizeCallbacks;
        std::vector<onKeyCallback> m_onKeyCallbacks;
        std::vector<onMouseButtonCallback> m_onMouseButtonCallbacks;
        std::vector<onCursorPosCallback> m_onCursorPosCallbacks;
        std::vector<onScrollCallback> m_onScrollCallbacks;
    };
} // namespace RMEngine
