#include <glm/glm.hpp>
#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include "opengl_manager.hpp"

namespace RMEngine
{
    // void OpenglManager::init()
    // {
    //     // 加载OpenGL函数
    //     if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    //     {
    //         LOG_ERROR_CORE("Fail to init GLAD!");
    //         exit(-1);
    //     }

    //     LOG_INFO_CORE("Init RMOpenglManager");
    //     m_lighting_pass.init();
    //     // m_lighting_pass.init("default.vs", "default.fs");
    // }

    // void OpenglManager::tick(float deltaTime)
    // {
    //     // 清理缓冲
    //     glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
    //     glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    //     m_lighting_pass.draw();
    // }

    // void OpenglManager::viewPortResize(int width, int height)
    // {
    //     // 窗口大小改变后对绘画布进行同步
    //     glViewport(0, 0, width, height);
    // }

    // void OpenglManager::clear()
    // {
    // }

} // namespace RMEngine