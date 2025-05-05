#include "render_system.hpp"
#include "function/window/window_system.hpp"

namespace RMEngine
{
#pragma region SceneFrameBuffer
    void RenderSystem::SceneFrameBuffer::init(float width, float height)
    {
        glGenFramebuffers(1, &m_framebuffer);
        glBindFramebuffer(GL_FRAMEBUFFER, m_framebuffer);
    
        glGenTextures(1, &m_texture);
        glBindTexture(GL_TEXTURE_2D, m_texture);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, NULL);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, m_texture, 0);
    
        glGenRenderbuffers(1, &m_renderbuffer);
        glBindRenderbuffer(GL_RENDERBUFFER, m_renderbuffer);
        glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH24_STENCIL8, width, height);
        glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_STENCIL_ATTACHMENT, GL_RENDERBUFFER, m_renderbuffer);
    
        if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
        {
            LOG_DEBUG_CORE("Framebuffer is not complete!");
            exit(-1);
        }
    
        glBindFramebuffer(GL_FRAMEBUFFER, 0);
        glBindTexture(GL_TEXTURE_2D, 0);
        glBindRenderbuffer(GL_RENDERBUFFER, 0);
    }

    RenderSystem::SceneFrameBuffer::~SceneFrameBuffer()
    {
        glDeleteFramebuffers(1, &m_framebuffer);
        glDeleteTextures(1, &m_texture);
        glDeleteRenderbuffers(1, &m_renderbuffer);
    }

    void RenderSystem::SceneFrameBuffer::bind() const
    {
        glBindFramebuffer(GL_FRAMEBUFFER, m_framebuffer);
    }

    void RenderSystem::SceneFrameBuffer::unbind() const
    {
        glBindFramebuffer(GL_FRAMEBUFFER, 0);
    }

    void RenderSystem::SceneFrameBuffer::resize(float width, float height)
    {
        if(width == m_width && height == m_height)
        {
            return;
        }

        // 目前保证Scene渲染不受形变
        float extent = std::max(width, height);
        m_width = m_height = extent;
        glBindFramebuffer(GL_FRAMEBUFFER, m_framebuffer);
        glBindTexture(GL_TEXTURE_2D, m_texture);
        // 重新分配纹理大小
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, NULL);
        glBindRenderbuffer(GL_RENDERBUFFER, m_renderbuffer);
        glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH24_STENCIL8, width, height);
        glBindFramebuffer(GL_FRAMEBUFFER, 0);

        LOG_DEBUG_CORE("Resize Scene FrameBuffer to {0}x{1}", width, height);
    }

    uint32_t RenderSystem::SceneFrameBuffer::getFrameTexture() const
    {
        return m_texture;
    }
#pragma endregion

    void RenderSystem::init(uint32_t screenWidth, uint32_t screenHeight)
    {
        // 初始化OpenGL
        setUpOpengl();

        // TODO：后续改为从Editor UI中拿取长宽
        auto screenSize = Dimension2D{screenWidth, screenHeight};
        // 初始化渲染场景
        m_render_scene.init(screenSize);

        auto viewPort = Rect2D{{screenWidth, screenHeight}, {0, 0}};
        // 初始化渲染管（目前为前向渲染）
        m_pipeline = std::make_unique<ForwardRenderPipeline>(viewPort);

        // 初始化渲染场景的FrameBuffer，并进行绑定
        m_framebuffer.init(screenWidth, screenHeight);
    }
    
    void RenderSystem::tick(float deltaTime)
    {
        // 绑定FrameBuffer
        m_framebuffer.bind();
        // 清理缓冲
        clearColorAndDepth();

        // 更新相机
        m_render_scene.tickEditorCamera(deltaTime);
        // 渲染场景
        m_render_scene.cookRenderableScene();

        m_pipeline->render(m_render_scene);

        m_framebuffer.unbind();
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
        glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
        // glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    }

    uint32_t RenderSystem::getFrameTexture() const
    {
        return m_framebuffer.getFrameTexture();
    }

    const Camera& RenderSystem::getMainCamera() const
    {
        return m_render_scene.getMainCamera();
    }

#pragma region Camera Control
    void RenderSystem::setCameraMovingState(Camera::CameraMovement state, bool isMoving)
    {
        // LOG_DEBUG_CORE("Camera Move: frame_id: {}; {}, {}", 
            // DebugTool::frameCount, static_cast<int>(state), isMoving);

        m_render_scene.m_editorCamera.setState(state, isMoving);
    }
    void RenderSystem::setCameraRotation(float xoffset, float yoffset)
    {
        if(xoffset == 0 && yoffset == 0)
            return;

        m_render_scene.m_editorCamera.processMouseMovement(xoffset, yoffset);
    }
    void RenderSystem::setCameraZoom(float yoffset)
    {
        if(yoffset == 0)
            return;
    
        m_render_scene.m_editorCamera.processMouseScroll(yoffset);
    }
    void RenderSystem::setCameraAcceleration(bool isAcceleration)
    {
        m_render_scene.m_editorCamera.UpdateAcceleration(isAcceleration);
    }

#pragma endregion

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
            m_render_scene.m_editorCamera.setMode(Camera::CameraMode::Editor);
            WindowSystem::getInstance().setFocusMode(true);
        }
        else
        {
            m_render_scene.m_editorCamera.setMode(Camera::CameraMode::Editor);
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
