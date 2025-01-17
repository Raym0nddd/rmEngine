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

int main()
{
    using namespace RMEngine;

    static float lastTime = 0.0f;
    static float deltaTime = 0.0f;

    // // 初始化GLFW
    // if (!glfwInit())
    // {
    //     return -1;
    // }
    // glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    // glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    // glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    // // 创建窗口
    // GLFWwindow *window = glfwCreateWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Test Render Pipeline", nullptr, nullptr);
    // if (!window)
    // {
    //     glfwTerminate();
    //     return -1;
    // }
    // glfwMakeContextCurrent(window);
    // // 加载OpenGL函数指针
    // if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    // {
    //     std::cerr << "Failed to initialize GLAD" << std::endl;
    //     return -1;
    // }
    // glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
    // glfwSetKeyCallback(window, RenderSystem::testMoveCameraCallback);
    // glfwSetCursorPosCallback(window, RenderSystem::testRotateCameraCallback);
    // glfwSetScrollCallback(window, RenderSystem::testZoomCameraCallback);
    // // 设置鼠标模式
    // glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

    // 初始化WindowSystem
    WindowSystemInitInfo initInfo =
        {
            800,                  // width
            800,                  // height
            "Test Window System", // window title
            false                 // fullscreen
        };
    RMEngine::WindowSystem::getInstance().init(initInfo);
    // 初始化RenderSystem
    RMEngine::RenderSystem::getInstance().init();

    // 注册Input事件
    auto &renderSystem = RMEngine::RenderSystem::getInstance();
    auto &windowSystem = RMEngine::WindowSystem::getInstance();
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

        RMEngine::RenderSystem::getInstance().tick(deltaTime);

        windowSystem.swapBuffers();
        windowSystem.pollEvents();
    }

    return 0;
}