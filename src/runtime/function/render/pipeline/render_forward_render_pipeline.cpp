#include "render_forward_render_pipeline.hpp"

namespace RMEngine
{
    ForwardRenderPipeline::ForwardRenderPipeline(const Rect2D& viewport)
    {
        m_lightingPass.setViewport(viewport);
    }

    void ForwardRenderPipeline::render(RenderScene& scene)
    {
        m_lightingPass.draw(scene);
    }

    void ForwardRenderPipeline::setViewport(const Rect2D& viewport)
    {
        m_lightingPass.setViewport(viewport);
    }
} // namespace RMEngine
