#pragma once

#include <GLFW/glfw3.h>
#include <stb/stb_image.h>
#include <vector>

#include "core/base/singleton_wrapper.hpp"
#include "function/window/window_system.hpp"
#include "./passes/opengl_lighting_pass.hpp"
#include "opengl_manager.hpp"

// 临时用来约束窗口大笑的长宽
extern const unsigned int SCREEN_WIDTH;
extern const unsigned int SCREEN_HEIGHT;

namespace RMEngine
{
    class RenderSystem : public Singleton<RenderSystem>
    {
    public:
        RenderSystem() = default;
        ~RenderSystem() = default;

        // 测试基本绘制流程
        void init();
        void prepareTestBoxDrawData();
        void prepareTestTriangleDrawData();

        void tick(float deltaTime);

        // opengl的绘制资源，后续放在resouce单例统一管理
        PointLight test_light;
        RMOpenglCamera m_render_camera;
        std::vector<Mesh> m_draw_mesh;

        // 临时挂几个callback,检查camera控制是否正常
        void testRightButtonPressCallback(int button, int action, int mods);
        void testWindowResizeCallback(int width, int height);
        void testMoveCameraCallback(int key, int scancode, int action, int mods);
        void testRotateCameraCallback(double xpos, double ypos);
        void testZoomCameraCallback(double xoffset, double yoffset);

        void registerInputCallbacks(WindowSystem&);

    private:
        OpenglManager m_opengl_manager;

        // 临时用于2D texture加载的工具函数，后续放到resouce单例中
        unsigned int loadTexture(char const *path)
        {
            unsigned int textureID;
            glGenTextures(1, &textureID);

            int width, height, nrComponents;
            unsigned char *data = stbi_load(path, &width, &height, &nrComponents, 0);
            if (data)
            {
                GLenum format;
                if (nrComponents == 1)
                    format = GL_RED;
                else if (nrComponents == 3)
                    format = GL_RGB;
                else if (nrComponents == 4)
                    format = GL_RGBA;

                glBindTexture(GL_TEXTURE_2D, textureID);
                glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data);
                glGenerateMipmap(GL_TEXTURE_2D);

                glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
                glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
                glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
                glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

                stbi_image_free(data);
            }
            else
            {
                LOG_ERROR_CORE("Texture at {0} failed to load", path);
                stbi_image_free(data);
            }

            return textureID;
        }
    };
} // namespace RMEngine