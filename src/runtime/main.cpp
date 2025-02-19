#include <GLFW/glfw3.h>
#include <glad/glad.h>

#include "function/render/render_system.hpp"
#include "function/window/window_system.hpp"

const unsigned int SCREEN_WIDTH = 800;
const unsigned int SCREEN_HEIGHT = 800;

void framebuffer_size_callback(GLFWwindow *window, int width, int height)
{
    LOG_INFO_CORE("Resize window to width: {}, height: {}", width, height);
    glViewport(0, 0, width, height);
}

int test_render_system()
{
    using namespace RMEngine;

    static float lastTime = 0.0f;
    static float deltaTime = 0.0f;

    // 初始化WindowSystem
    WindowSystemInitInfo initInfo =
        {
            800,                  // width
            800,                  // height
            "Test Window System", // window title
            false                 // fullscreen
        };
    WindowSystem::getInstance().init(initInfo);
    // 初始化RenderSystem
    RenderSystem::getInstance().init();

    // 注册Input事件
    auto &renderSystem = RenderSystem::getInstance();
    auto &windowSystem = WindowSystem::getInstance();
    renderSystem.registerInputCallbacks(windowSystem);

    // 渲染循环
    while (!(windowSystem.shouldClose()))
    {
        float currentFrame = glfwGetTime();
        deltaTime = currentFrame - lastTime;
        lastTime = currentFrame;

        // 计算fps
        static int frameCount = 0;
        static float elapsedTime = 0.0f;
        frameCount++;
        elapsedTime += deltaTime;
        if (elapsedTime >= 1.0f)
        {
            float fps = frameCount / elapsedTime;
            std::string title = "Test Render Pipeline - FPS: " + std::to_string(fps);
            windowSystem.setTitle(title.c_str());
            frameCount = 0;
            elapsedTime = 0.0f;
        }

        RenderSystem::getInstance().tick(deltaTime);

        windowSystem.swapBuffers();
        windowSystem.pollEvents();
    }

    return 0;
}