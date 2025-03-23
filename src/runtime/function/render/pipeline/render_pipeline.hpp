#pragma once

#include "../opengl_texture.hpp"

namespace RMEngine
{
    class RenderScene;
    class RenderPipeline
    {
    public:
        RenderPipeline() = default;
        ~RenderPipeline() = default;

        virtual void render(RenderScene&) = 0;
        virtual void setViewport(const Rect2D& viewport) = 0;
    };
} // namespace RMEngine