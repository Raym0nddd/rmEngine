#pragma once

#include "render_camera.hpp"
#include "opengl_mesh.hpp"
#include "./passes/opengl_lighting_pass.hpp"
                                                                     

namespace RMEngine
{
    class RMOpenglManager
    {
    public:
        RMOpenglManager() = default;
        ~RMOpenglManager() = default;

        void syncScene();

        void tick(float deltaTime);
        void init();

        void viewPortResize(int, int);

        // 清理framebuffer
        void clear();

    private:
        RMOpenglLightingPass m_lighting_pass;
    };
} // namespace RMEngine
