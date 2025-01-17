#pragma once

#include "../opengl_shader.hpp"
#include "../opengl_mesh.hpp"

namespace RMEngine
{
    class RMOpenglDirectionLightPass
    {
    public:
        RMOpenglDirectionLightPass();
        ~RMOpenglDirectionLightPass();
        
        void init();
        void draw();
        void clear();
    private:
        RMOpenglShader m_shader_programe;
        


    };
} // namespcae RMEngine