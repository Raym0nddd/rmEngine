#pragma once

#include "opengl_shader.hpp"

namespace RMEngine
{
    class RMOpenglLightingPass
    {
    public:
        RMOpenglLightingPass();
        ~RMOpenglLightingPass();
        
        void init();
        void draw();
        void clear();

        RMOpenglShader m_shader;
    private:
    };
} // namespcae RMEngine