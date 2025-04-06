#include "opengl_lighting_pass.hpp"
#include "../render_light.hpp"
#include "../render_scene.hpp"

namespace RMEngine
{
    void LightingPass::setUpLights(RenderScene &renderScene)
    {
        // 方向光设置
        auto DirectionalLights = renderScene.getDirectionalLights();
        auto dirLightCount = std::min((int)DirectionalLights.size(), MAX_DIRECTIONAL_LIGHTS);
        for (int i = 0; i < dirLightCount; i++)
        {
            std::string baseName = "dirLights[" + std::to_string(i) + "]";
            // 设置光源
            setVec3(baseName + ".direction", DirectionalLights[i].direction);
            setVec3(baseName + ".color", DirectionalLights[i].color);
            setVec3(baseName + ".intensity", DirectionalLights[i].intensity);
        }
        // 设置uniform光源数量
        setInt("dirLightCount", dirLightCount);
        // LOG_DEBUG_CORE("Set dirLightCount: {0}", dirLightCount);

        // 点光源设置
        auto PointLights = renderScene.getPointLights();
        auto pointLightCount = std::min((int)PointLights.size(), MAX_POINT_LIGHTS);
        for (int i = 0; i < pointLightCount; i++)
        {
            std::string baseName = "pointLights[" + std::to_string(i) + "]";
            // 设置光源
            setVec3(baseName + ".position", PointLights[i].position);
            setVec3(baseName + ".color", PointLights[i].color);
            setVec3(baseName + ".intensity", PointLights[i].intensity);
        }
        // 设置uniform光源数量
        setInt("pointLightCount", pointLightCount);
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
        configSettings();

        auto renderables = scene.getRenderables();
        // 渲染每一个Renderable
        for (auto &renderable : renderables)
        {
            renderable.material->useMaterial(*this);

            // 设置模型矩阵
            setMat4("model", renderable.transform.getModelMatrix());
            // setTransform(glm::mat4(1.0f));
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