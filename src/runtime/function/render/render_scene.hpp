#pragma once

#include "renderable.hpp"
#include "render_light.hpp"
#include "render_camera.hpp"

#include <vector>

namespace RMEngine
{
    struct Dimension2D;

    class RenderScene
    {
    friend class RenderSystem;

    public:
        void init(Dimension2D);
        void cookRenderableScene();
        void resetRenderableScene();

        std::vector<Renderable>& getRenderables() { return m_renderables; }
        std::vector<PointLight>& getPointLights() { return m_pointLights; }
        std::vector<DirectionalLight>& getDirectionalLights() { return m_directionalLights; }
        std::vector<Camera>& getCameras() { return m_cameras; }
        const Camera& getMainCamera() const;
        
    private:
        void tickEditorCamera(float);  // 更新编辑器相机

        std::vector<Renderable> m_renderables;
        std::vector<PointLight> m_pointLights;
        std::vector<DirectionalLight> m_directionalLights;
        std::vector<Camera> m_cameras;
        
        Camera m_editorCamera;
    };
} // namespace RMEngine
