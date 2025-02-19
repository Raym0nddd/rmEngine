#pragma once

#include "../opengl_shader.hpp"

namespace RMEngine
{
    class OpenglLightingPass
    {
    public:
        OpenglLightingPass() = default;
        ~OpenglLightingPass() = default;
        
        void init(std::string vertexShaderName="blinn_phone.vs", std::string fragmentShaderName="blinn_phone.fs");
        void draw();
        void clear();

    private:
        OpenglShaderPrograme m_current_shader;
    };
} // namespcae RMEngine