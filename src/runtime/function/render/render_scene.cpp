#include "framework/scene/scene_manager.hpp"
#include "framework/component/component.hpp"
#include "render_scene.hpp"
#include "render_resource.hpp"

namespace RMEngine
{
    void RenderScene::init(Dimension2D screenSize)
    {
        // 初始化摄像机
        m_editorCamera.setZoom(90.0, screenSize.width / screenSize.height);
        m_editorCamera.lookAt(glm::vec3(0.0f, 0.0f, 5.0f), glm::vec3(0.0f, 0.0f, 0.0f));
    }

    // 目前是每帧重置，后续会改为每帧增量更新
    void RenderScene::cookRenderableScene()
    {
        // 清空之前的数据
        resetRenderableScene();

        // 获取当前场景
        auto scene = SceneManager::getInstance().getCurrentScene();

        // Renderable
        auto view = scene->getRegistry().view<TransformComponent, MeshFilterComponent, MeshRendererComponent>();
        for (auto entity : view)
        {
            // TODO: 为Renderable增加Transform信息，用于Model矩阵构造
            auto &transform = view.get<TransformComponent>(entity);
            auto &meshFilter = view.get<MeshFilterComponent>(entity);
            auto &meshRenderer = view.get<MeshRendererComponent>(entity);

            // 如果Mesh还没有加载，就加载
            if (meshFilter.meshes.empty())
            {
                meshFilter.meshes = RenderResource::getInstance().createModel(meshFilter.meshRes);
            }

            // 对每个Mesh创建一个Renderable
            // FIXME：目前同一GO的Mesh公用一个Mat，贴图等，SubMesh相关功能后续再加入
            for (auto &mesh : meshFilter.meshes)
            {
                m_renderables.emplace_back(Renderable{
                    RenderableType::Default,
                    Transform{transform.position, transform.rotationEuler, transform.scale},
                    mesh,
                    meshRenderer.material});
            }
        }

        // 点光源
        auto pointLightView = scene->getRegistry().view<TransformComponent, PointLightComponent>();
        for (auto entity : pointLightView)
        {
            auto &transform = pointLightView.get<TransformComponent>(entity);
            auto &light = pointLightView.get<PointLightComponent>(entity);

            m_pointLights.emplace_back(PointLight{
                transform.position,
                light.color,
                light.intensity});
        }

        // 方向光
        auto directionalLightView = scene->getRegistry().view<TransformComponent, DirectionalLightComponent>();
        for (auto entity : directionalLightView)
        {
            auto &transform = directionalLightView.get<TransformComponent>(entity);
            auto &light = directionalLightView.get<DirectionalLightComponent>(entity);

            m_directionalLights.emplace_back(DirectionalLight{
                light.direction,
                light.color,
                light.intensity});
        }
    }

    void RenderScene::resetRenderableScene()
    {
        // 清空所有数据
        m_renderables.clear();
        m_pointLights.clear();
        m_directionalLights.clear();
        m_cameras.clear();
    }

    const Camera &RenderScene::getMainCamera() const
    {
        // FIXME:目前只有一个编辑器Camera，后续根据mode返回不同的Camera
        return m_editorCamera;
    }

    void RenderScene::tickEditorCamera(float deltaTime)
    {
        m_editorCamera.tick(deltaTime);
    }

} // namespace RMEngine