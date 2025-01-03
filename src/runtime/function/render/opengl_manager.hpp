#pragma once

#include "render_camera.hpp"

namespace RMEngine
{
    class RMOpenglManager
    {
    public:
        RMOpenglManager();
        ~RMOpenglManager();

    private:
        RMOpenglCamera m_camera;
        
    };
} // namespace RMEngine
