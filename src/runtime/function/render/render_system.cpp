#include "render_system.hpp"
#define STB_IMAGE_IMPLEMENTATION
#include <stb/stb_image.h>

extern const unsigned int SCREEN_WIDTH;
extern const unsigned int SCREEN_HEIGHT;

namespace RMEngine
{
    void RenderSystem::init()
    {
        m_opengl_manager.init();
        prepareTestBoxDrawData();
        // prepareTestTriangleDrawData();
    }

    void RenderSystem::tick(float deltaTime)
    {
        m_opengl_manager.tick(deltaTime);
        m_render_camera.tick(deltaTime);
    }
#pragma region Test Camera Control Callback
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
            m_render_camera.setMode(RMOpenglCamera::CameraMode::EditorFocus);
            WindowSystem::getInstance().setFocusMode(true);
        }
        else
        {
            m_render_camera.setMode(RMOpenglCamera::CameraMode::EditorIdle);
            m_render_camera.clearState();
            WindowSystem::getInstance().setFocusMode(false);
        }
    }
    void RenderSystem::testWindowResizeCallback(int width, int height)
    {
        m_opengl_manager.viewPortResize(width, height);
    }
    void RenderSystem::testMoveCameraCallback(int key, int scancode, int action, int mods)
    {
        if (key == GLFW_KEY_W && action == GLFW_PRESS)
        {
            m_render_camera.setState(RMOpenglCamera::CameraMovement::Forward, true);
        }
        else if (key == GLFW_KEY_S && action == GLFW_PRESS)
        {
            m_render_camera.setState(RMOpenglCamera::CameraMovement::Backward, true);
        }
        else if (key == GLFW_KEY_A && action == GLFW_PRESS)
        {
            m_render_camera.setState(RMOpenglCamera::CameraMovement::Left, true);
        }
        else if (key == GLFW_KEY_D && action == GLFW_PRESS)
        {
            m_render_camera.setState(RMOpenglCamera::CameraMovement::Right, true);
        }
        else if (key == GLFW_KEY_Q && action == GLFW_PRESS)
        {
            m_render_camera.setState(RMOpenglCamera::CameraMovement::Up, true);
        }
        else if (key == GLFW_KEY_E && action == GLFW_PRESS)
        {
            m_render_camera.setState(RMOpenglCamera::CameraMovement::Down, true);
        }
        else if (key == GLFW_KEY_W && action == GLFW_RELEASE)
        {
            m_render_camera.setState(RMOpenglCamera::CameraMovement::Forward, false);
        }
        else if (key == GLFW_KEY_S && action == GLFW_RELEASE)
        {
            m_render_camera.setState(RMOpenglCamera::CameraMovement::Backward, false);
        }
        else if (key == GLFW_KEY_A && action == GLFW_RELEASE)
        {
            m_render_camera.setState(RMOpenglCamera::CameraMovement::Left, false);
        }
        else if (key == GLFW_KEY_D && action == GLFW_RELEASE)
        {
            m_render_camera.setState(RMOpenglCamera::CameraMovement::Right, false);
        }
        else if (key == GLFW_KEY_Q && action == GLFW_RELEASE)
        {
            m_render_camera.setState(RMOpenglCamera::CameraMovement::Up, false);
        }
        else if (key == GLFW_KEY_E && action == GLFW_RELEASE)
        {
            m_render_camera.setState(RMOpenglCamera::CameraMovement::Down, false);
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
        m_render_camera.processMouseMovement(xoffset, yoffset);
    }

    void RenderSystem::testZoomCameraCallback(double xoffset, double yoffset)
    {
        m_render_camera.processMouseScroll(yoffset);
    }
#pragma endregion

    void RenderSystem::prepareTestBoxDrawData()
    {
        // 初始化光源
        test_light.position = glm::vec3(1.2f, 1.0f, 2.0f);
        test_light.intensity = glm::vec3(0.3);

        // 初始化摄像机
        m_render_camera.setZoom(90.0, SCREEN_WIDTH / SCREEN_HEIGHT);
        m_render_camera.lookAt(glm::vec3(0.0f, 0.0f, 5.0f), glm::vec3(0.0f, 0.0f, 0.0f));

        // 准备vertecies
        std::vector<Vertex> vertices = {
            {{-0.5f, -0.5f, -0.5f}, {0.0f, 0.0f, -1.0f}, {0.0f, 0.0f}},
            {{0.5f, -0.5f, -0.5f}, {0.0f, 0.0f, -1.0f}, {1.0f, 0.0f}},
            {{0.5f, 0.5f, -0.5f}, {0.0f, 0.0f, -1.0f}, {1.0f, 1.0f}},
            {{0.5f, 0.5f, -0.5f}, {0.0f, 0.0f, -1.0f}, {1.0f, 1.0f}},
            {{-0.5f, 0.5f, -0.5f}, {0.0f, 0.0f, -1.0f}, {0.0f, 1.0f}},
            {{-0.5f, -0.5f, -0.5f}, {0.0f, 0.0f, -1.0f}, {0.0f, 0.0f}},

            {{-0.5f, -0.5f, 0.5f}, {0.0f, 0.0f, 1.0f}, {0.0f, 0.0f}},
            {{0.5f, -0.5f, 0.5f}, {0.0f, 0.0f, 1.0f}, {1.0f, 0.0f}},
            {{0.5f, 0.5f, 0.5f}, {0.0f, 0.0f, 1.0f}, {1.0f, 1.0f}},
            {{0.5f, 0.5f, 0.5f}, {0.0f, 0.0f, 1.0f}, {1.0f, 1.0f}},
            {{-0.5f, 0.5f, 0.5f}, {0.0f, 0.0f, 1.0f}, {0.0f, 1.0f}},
            {{-0.5f, -0.5f, 0.5f}, {0.0f, 0.0f, 1.0f}, {0.0f, 0.0f}},

            {{-0.5f, 0.5f, 0.5f}, {-1.0f, 0.0f, 0.0f}, {1.0f, 0.0f}},
            {{-0.5f, 0.5f, -0.5f}, {-1.0f, 0.0f, 0.0f}, {1.0f, 1.0f}},
            {{-0.5f, -0.5f, -0.5f}, {-1.0f, 0.0f, 0.0f}, {0.0f, 1.0f}},
            {{-0.5f, -0.5f, -0.5f}, {-1.0f, 0.0f, 0.0f}, {0.0f, 1.0f}},
            {{-0.5f, -0.5f, 0.5f}, {-1.0f, 0.0f, 0.0f}, {0.0f, 0.0f}},
            {{-0.5f, 0.5f, 0.5f}, {-1.0f, 0.0f, 0.0f}, {1.0f, 0.0f}},

            {{0.5f, 0.5f, 0.5f}, {1.0f, 0.0f, 0.0f}, {1.0f, 0.0f}},
            {{0.5f, 0.5f, -0.5f}, {1.0f, 0.0f, 0.0f}, {1.0f, 1.0f}},
            {{0.5f, -0.5f, -0.5f}, {1.0f, 0.0f, 0.0f}, {0.0f, 1.0f}},
            {{0.5f, -0.5f, -0.5f}, {1.0f, 0.0f, 0.0f}, {0.0f, 1.0f}},
            {{0.5f, -0.5f, 0.5f}, {1.0f, 0.0f, 0.0f}, {0.0f, 0.0f}},
            {{0.5f, 0.5f, 0.5f}, {1.0f, 0.0f, 0.0f}, {1.0f, 0.0f}},

            {{-0.5f, -0.5f, -0.5f}, {0.0f, -1.0f, 0.0f}, {0.0f, 1.0f}},
            {{0.5f, -0.5f, -0.5f}, {0.0f, -1.0f, 0.0f}, {1.0f, 1.0f}},
            {{0.5f, -0.5f, 0.5f}, {0.0f, -1.0f, 0.0f}, {1.0f, 0.0f}},
            {{0.5f, -0.5f, 0.5f}, {0.0f, -1.0f, 0.0f}, {1.0f, 0.0f}},
            {{-0.5f, -0.5f, 0.5f}, {0.0f, -1.0f, 0.0f}, {0.0f, 0.0f}},
            {{-0.5f, -0.5f, -0.5f}, {0.0f, -1.0f, 0.0f}, {0.0f, 1.0f}},

            {{-0.5f, 0.5f, -0.5f}, {0.0f, 1.0f, 0.0f}, {0.0f, 1.0f}},
            {{0.5f, 0.5f, -0.5f}, {0.0f, 1.0f, 0.0f}, {1.0f, 1.0f}},
            {{0.5f, 0.5f, 0.5f}, {0.0f, 1.0f, 0.0f}, {1.0f, 0.0f}},
            {{0.5f, 0.5f, 0.5f}, {0.0f, 1.0f, 0.0f}, {1.0f, 0.0f}},
            {{-0.5f, 0.5f, 0.5f}, {0.0f, 1.0f, 0.0f}, {0.0f, 0.0f}},
            {{-0.5f, 0.5f, -0.5f}, {0.0f, 1.0f, 0.0f}, {0.0f, 1.0f}}};

        // 准备indecies
        std::vector<unsigned int> indices(vertices.size());
        for (unsigned int i = 0; i < vertices.size(); i++)
        {
            indices[i] = i;
        }

        // 加载并准备texture
        Texture diffuseMap, specularMap;
        diffuseMap.type = Texture::TYPE_DIFFUSE;
        diffuseMap.path = "../../../../asset/texture/container2.png";
        diffuseMap.id = loadTexture(diffuseMap.path.c_str());
        specularMap.type = Texture::TYPE_SPECULAR;
        specularMap.path = "../../../../asset/texture/container2_specular.png";
        specularMap.id = loadTexture(specularMap.path.c_str());
        std::vector<Texture> textures{
            diffuseMap,
            specularMap};

        m_draw_mesh.emplace_back(vertices, indices, textures);
    }

    void RenderSystem::prepareTestTriangleDrawData()
    {
        // 初始化相机
        auto &render_camera = RenderSystem::getInstance().m_render_camera;
        render_camera.setZoom(45.0, SCREEN_WIDTH / SCREEN_HEIGHT);
        render_camera.lookAt(glm::vec3(0.0f, 0.0f, 3.0f), glm::vec3(0.0f, 0.0f, 0.0f));

        // 初始化vertices
        std::vector<Vertex> vertices = {
            // Vertex(glm::vec3(0.5f, 0.5f, 0.0f)),
            // Vertex(glm::vec3(0.5f, -0.5f, 0.0f)),
            // Vertex(glm::vec3(-0.5f, -0.5f, 0.0f)),
            // Vertex(glm::vec3(-0.5f, 0.5f, 0.0f)),
            Vertex({0.5f, 0.5f, 0.0f}),
            Vertex({0.5f, -0.5f, 0.0f}),
            Vertex({-0.5f, -0.5f, 0.0f}),
            Vertex({-0.5f, 0.5f, 0.0f}),
        };

        // 初始化indices
        std::vector<unsigned int> indices = {
            0, 1, 3,
            1, 2, 3};

        m_draw_mesh.emplace_back(Mesh(vertices, indices, {}));
    }

} // namespace RMEngine
