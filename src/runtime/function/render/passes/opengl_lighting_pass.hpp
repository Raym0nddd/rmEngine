#pragma once

#include "opengl_base_pass.hpp"

#include <glad/glad.h>

namespace RMEngine
{
    class RenderScene;

    class LightingPass : public BasePass
    {
    public:
        // FIXME：调试用，后续会改为其他的
        LightingPass(bool debug = false) : BasePass(debug) {};
        ~LightingPass() = default;
        
        void draw(RenderScene&) override;
        void clear();
        
    protected:
        // 需要和Shader对齐
        static constexpr int MAX_DIRECTIONAL_LIGHTS = 4;
        static constexpr int MAX_POINT_LIGHTS = 4;
        

        void setUpCamera(RenderScene&);
        void setUpLights(RenderScene&);
    };
} // namespcae RMEngine