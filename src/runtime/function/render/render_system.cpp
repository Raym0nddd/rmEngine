#include "render_system.hpp"
#include "function/window/window_system.hpp"

namespace RMEngine
{
    void RenderSystem::init()
    {
        // 初始化OpenGL
        setUpOpengl();

        auto screenSize = Dimension2D{SCREEN_WIDTH, SCREEN_HEIGHT};
        // 初始化渲染场景
        m_render_scene.init(screenSize);

        auto viewPort = Rect2D{{SCREEN_WIDTH, SCREEN_HEIGHT}, {0, 0}};
        // 初始化渲染管（目前为前向渲染）
        m_pipeline = std::make_unique<ForwardRenderPipeline>(viewPort);
    }

    void RenderSystem::tick(float deltaTime)
    {
        // 清理缓冲
        clearColorAndDepth();

        // 更新相机
        m_render_scene.tickEditorCamera(deltaTime);
        // 渲染场景
        m_render_scene.cookRenderableScene();

        m_pipeline->render(m_render_scene);
    }

    void RenderSystem::setUpOpengl() const
    {
        // 加载OpenGL函数
        if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
        {
            LOG_ERROR_CORE("Fail to init GLAD!");
            exit(-1);
        }

        LOG_DEBUG_CORE("Opengl Init Success! with {0}", reinterpret_cast<const char*>(glGetString(GL_VERSION)));
    }

    // ！！！注意：频繁调用会影响性能
    void RenderSystem::checkOpenglError() const
    {
        GLenum error = glGetError();
        if (error != GL_NO_ERROR)
        {
            LOG_ERROR_CORE("OpenGL Error: {0}", error);
        }
    }

    void RenderSystem::clearColorAndDepth() const
    {
        // glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
        glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    }

#pragma region Test Camera Control Callback(后续会放到EditorUI中绑定)
    void RenderSystem::registerInputCallbacks(WindowSystem &windowSystem)
    {
        windowSystem.registerOnMouseButtonCallback(std::bind(&RenderSystem::testRightButtonPressCallback,
                                                             this, std::placeholders::_1, std::placeholders::_2, std::placeholders::_3));
        windowSystem.registerOnResizeCallback(std::bind(&RenderSystem::testWindowResizeCallback,
                                                        this, std::placeholders::_1, std::placeholders::_2));
        windowSystem.registerOnKeyCallback(std::bind(&RenderSystem::testMoveCameraCallback,
                                                     this, std::placeholders::_1, std::placeholders::_2, std::placeholders::_3, std::placeholders::_4));
        windowSystem.registerOnCursorPosCallback(std::bind(&RenderSystem::testRotateCameraCallback,
                                                           this, std::placeholders::_1, std::placeholders::_2));
        windowSystem.registerOnScrollCallback(std::bind(&RenderSystem::testZoomCameraCallback,
                                                        this, std::placeholders::_1, std::placeholders::_2));
    }

    void RenderSystem::testRightButtonPressCallback(int button, int action, int mods)
    {
        if (button == GLFW_MOUSE_BUTTON_RIGHT && action == GLFW_PRESS)
        {
            m_render_scene.m_editorCamera.setMode(Camera::CameraMode::EditorFocus);
            WindowSystem::getInstance().setFocusMode(true);
        }
        else
        {
            m_render_scene.m_editorCamera.setMode(Camera::CameraMode::EditorIdle);
            m_render_scene.m_editorCamera.clearState();
            WindowSystem::getInstance().setFocusMode(false);
        }
    }
    void RenderSystem::testWindowResizeCallback(int width, int height)
    {
        Rect2D viewport = {{static_cast<size_t>(width), static_cast<size_t>(height)}, {0, 0}};
        m_pipeline->setViewport(viewport);
    }
    void RenderSystem::testMoveCameraCallback(int key, int scancode, int action, int mods)
    {
        if (key == GLFW_KEY_W && action == GLFW_PRESS)
        {
            m_render_scene.m_editorCamera.setState(Camera::CameraMovement::Forward, true);
        }
        else if (key == GLFW_KEY_S && action == GLFW_PRESS)
        {
            m_render_scene.m_editorCamera.setState(Camera::CameraMovement::Backward, true);
        }
        else if (key == GLFW_KEY_A && action == GLFW_PRESS)
        {
            m_render_scene.m_editorCamera.setState(Camera::CameraMovement::Left, true);
        }
        else if (key == GLFW_KEY_D && action == GLFW_PRESS)
        {
            m_render_scene.m_editorCamera.setState(Camera::CameraMovement::Right, true);
        }
        else if (key == GLFW_KEY_Q && action == GLFW_PRESS)
        {
            m_render_scene.m_editorCamera.setState(Camera::CameraMovement::Up, true);
        }
        else if (key == GLFW_KEY_E && action == GLFW_PRESS)
        {
            m_render_scene.m_editorCamera.setState(Camera::CameraMovement::Down, true);
        }
        else if (key == GLFW_KEY_W && action == GLFW_RELEASE)
        {
            m_render_scene.m_editorCamera.setState(Camera::CameraMovement::Forward, false);
        }
        else if (key == GLFW_KEY_S && action == GLFW_RELEASE)
        {
            m_render_scene.m_editorCamera.setState(Camera::CameraMovement::Backward, false);
        }
        else if (key == GLFW_KEY_A && action == GLFW_RELEASE)
        {
            m_render_scene.m_editorCamera.setState(Camera::CameraMovement::Left, false);
        }
        else if (key == GLFW_KEY_D && action == GLFW_RELEASE)
        {
            m_render_scene.m_editorCamera.setState(Camera::CameraMovement::Right, false);
        }
        else if (key == GLFW_KEY_Q && action == GLFW_RELEASE)
        {
            m_render_scene.m_editorCamera.setState(Camera::CameraMovement::Up, false);
        }
        else if (key == GLFW_KEY_E && action == GLFW_RELEASE)
        {
            m_render_scene.m_editorCamera.setState(Camera::CameraMovement::Down, false);
        }
    }

    void RenderSystem::testRotateCameraCallback(double xpos, double ypos)
    {
        // FIXME:这里的firstMouse需要在每次Focusmode转换的时候进行refresh
        static bool firstMouse = true;
        static float lastX = 0.0f;
        static float lastY = 0.0f;

        if (firstMouse)
        {
            lastX = xpos;
            lastY = ypos;
            firstMouse = false;
        }

        float xoffset = xpos - lastX;
        float yoffset = lastY - ypos; // 反过来，使得y从下向上变大
        lastX = xpos;
        lastY = ypos;

        // LOG_DEBUG_CORE("Mouse Move: x {0}, y {1}, xoffset {2} yoffset {3}", xpos, ypos, xoffset, yoffset);
        m_render_scene.m_editorCamera.processMouseMovement(xoffset, yoffset);
    }

    void RenderSystem::testZoomCameraCallback(double xoffset, double yoffset)
    {
        m_render_scene.m_editorCamera.processMouseScroll(yoffset);
    }
#pragma endregion
} // namespace RMEngine
