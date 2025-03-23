#include "function/render/render_system.hpp"
#include "function/window/window_system.hpp"
#include "framework/scene/scene_manager.hpp"

const unsigned int SCREEN_WIDTH = 1000;
const unsigned int SCREEN_HEIGHT = 1000;

int main()
{
    using namespace RMEngine;

    static float lastTime = 0.0f;
    static float deltaTime = 0.0f;

    // 初始化WindowSystem
    WindowSystemInitInfo initInfo =
        {
            SCREEN_WIDTH,                  // width
            SCREEN_HEIGHT,                  // height
            "Test Window System", // window title
            false                 // fullscreen
        };
    WindowSystem::getInstance().init(initInfo);
    // 初始化RenderSystem
    RenderSystem::getInstance().init();
    // 初始化SceneManager
    SceneManager::getInstance().init();

    // 注册Input事件
    auto &renderSystem = RenderSystem::getInstance();
    auto &windowSystem = WindowSystem::getInstance();
    renderSystem.registerInputCallbacks(windowSystem);

    // 渲染循环
    while (!(windowSystem.shouldClose()))
    {
        #include <chrono>
        #include <thread>
        std::this_thread::sleep_for(std::chrono::milliseconds(20));
        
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
        SceneManager::getInstance().tick(deltaTime);

        windowSystem.swapBuffers();
        windowSystem.pollEvents();
    }


    return 0;
}