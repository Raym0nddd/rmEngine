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
    public:
        RenderSystem() = default;
        ~RenderSystem() = default;

        // 测试基本绘制流程
        void init();

        void tick(float deltaTime);

        // 临时挂几个callback,检查camera控制是否正常
        void testRightButtonPressCallback(int button, int action, int mods);
        void testWindowResizeCallback(int width, int height);
        void testMoveCameraCallback(int key, int scancode, int action, int mods);
        void testRotateCameraCallback(double xpos, double ypos);
        void testZoomCameraCallback(double xoffset, double yoffset);

        void registerInputCallbacks(WindowSystem&);

    private:
        void setUpOpengl() const;
        void checkOpenglError() const;
        void clearColorAndDepth() const;

        Camera m_editor_camera;
        RenderScene m_render_scene;
        std::unique_ptr<RenderPipeline> m_pipeline;

    };
} // namespace RMEngine