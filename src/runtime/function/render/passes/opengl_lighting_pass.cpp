#include "opengl_lighting_pass.hpp"
#include "../render_light.hpp"
#include "../render_scene.hpp"

namespace RMEngine
{
    void LightingPass::setUpLights(RenderScene &renderScene)
    {
        // 方向光设置
        auto DirectionalLights = renderScene.getDirectionalLights();
        for (int i = 0; i < DirectionalLights.size(); i++)
        {
            std::string baseName = "directionalLight[" + std::to_string(i) + "]";
            // 设置光源
            setVec3(baseName + ".direction", DirectionalLights[i].direction);
            setVec3(baseName + ".color", DirectionalLights[i].color);
            setVec3(baseName + ".intensity", DirectionalLights[i].intensity);
        }
        // 设置uniform光源数量
        setInt("directionalLightNum", DirectionalLights.size());
    }

    void LightingPass::setUpCamera(RenderScene &renderScene)
    {
        // 设置相机
        auto mainCamera = renderScene.getMainCamera();
        setMat4("view", mainCamera.getViewMatrix());
        setMat4("projection", mainCamera.getProjectionMatrix());
        setVec3("viewPos", mainCamera.getPosition());
    }

    void LightingPass::draw(RenderScene &scene)
    {
        auto renderables = scene.getRenderables();
        // 渲染每一个Renderable
        for (auto &renderable : renderables)
        {
            renderable.matertial.useMaterial(*this);

            // 设置模型矩阵
            // setMat4("model", renderable.transform.getModelMatrix());
            setTransform(glm::mat4(1.0f));
            setMesh(renderable.mesh);

            // 设置光照参数
            setUpLights(scene);
            // 设置相机参数
            setUpCamera(scene);

            // 执行条件检查并进行绘制
            drawInner();
        }
    }
} // namespace RMEngine