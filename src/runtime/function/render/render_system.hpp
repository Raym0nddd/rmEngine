#pragma once
#include "render_scene.hpp"
#include "core/base/singleton_wrapper.hpp"
#include "function/window/window_system.hpp"
#include "pipeline/render_forward_render_pipeline.hpp"

#include <GLFW/glfw3.h>
#include <vector>

// 临时用来约束窗口大笑的长宽
extern const unsigned int SCREEN_WIDTH;
extern const unsigned int SCREEN_HEIGHT;

namespace RMEngine
{
    class RenderSystem : public Singleton<RenderSystem>
    {
        // 提供给ImGui进行渲染的FrameBuffer
        class SceneFrameBuffer
        {
        public:
            SceneFrameBuffer() = default;
            ~SceneFrameBuffer();

            void init(float width, float height);
            uint32_t getFrameTexture() const;
            void getSide(float &width, float &height) const;
            void resize(float width, float height);
            void bind() const;
            void unbind() const;

        private:
            float m_width = 0.0f;
            float m_height = 0.0f;

            uint32_t m_framebuffer = 0;
            uint32_t m_texture = 0;
            uint32_t m_renderbuffer = 0;
        };

    public:
        RenderSystem() = default;
        ~RenderSystem() = default;

        // 测试基本绘制流程
        void init(uint32_t, uint32_t);

        void tick(float deltaTime);

        uint32_t getFrameTexture() const;

        // 临时挂几个callback,检查camera控制是否正常
        void testRightButtonPressCallback(int button, int action, int mods);
        void testWindowResizeCallback(int width, int height);
        void testMoveCameraCallback(int key, int scancode, int action, int mods);
        void testRotateCameraCallback(double xpos, double ypos);
        void testZoomCameraCallback(double xoffset, double yoffset);
        void registerInputCallbacks(WindowSystem &);

        // 相机控制相关函数
        void setCameraMovingState(Camera::CameraMovement state, bool isMoving = true);
        void setCameraRotation(float xoffset, float yoffset);
        void setCameraZoom(float yoffset);
        void setCameraAcceleration(bool isAcceleration = true);

        const Camera& getMainCamera() const;

    private:
        void setUpOpengl() const;
        void checkOpenglError() const;
        void clearColorAndDepth() const;

        RenderScene m_render_scene;
        std::unique_ptr<RenderPipeline> m_pipeline;
        SceneFrameBuffer m_framebuffer;
    };
} // namespace RMEngine