#pragma once

#include "../opengl_shader.hpp"

namespace RMEngine
{
    class RMOpenglLightingPass
    {
    public:
        RMOpenglLightingPass() = default;
        ~RMOpenglLightingPass() = default;
        
        void init(std::string vertexShaderName="blinn_phone.vs", std::string fragmentShaderName="blinn_phone.fs");
        void draw();
        void clear();

    private:
        RMOpenglShader m_current_shader;
    };
} // namespcae RMEngine