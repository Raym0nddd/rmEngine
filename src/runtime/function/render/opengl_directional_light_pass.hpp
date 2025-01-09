#pragma once

#include "opengl_shader.hpp"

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
    };
} // namespcae RMEngine