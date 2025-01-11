#pragma once

#include "render_camera.hpp"
#include "opengl_directional_light_pass.hpp"

namespace RMEngine
{
    class RMOpenglManager
    {
    public:
        RMOpenglManager();
        ~RMOpenglManager();

        // 清理framebuffer
        void clear();

    private:
        RMOpenglCamera m_camera;

        int init();

        
    };
} // namespace RMEngine
