#pragma once

#include "render_pipeline.hpp"
#include "../passes/opengl_lighting_pass.hpp"

namespace RMEngine
{
    class RenderScene;
    // 前向渲染管线
    class ForwardRenderPipeline : public RenderPipeline
    {
    public:
        ForwardRenderPipeline(const Rect2D& viewport);
        ~ForwardRenderPipeline() = default;

        void render(RenderScene&) override;
        void setViewport(const Rect2D& viewport) override;

    private:
        LightingPass m_lightingPass;
    };
} // namespace RMEngine