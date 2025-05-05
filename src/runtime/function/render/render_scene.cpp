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
        auto view = scene->getRegistry().view<GameObjectBaseComponent, TransformComponent, MeshFilterComponent, MeshRendererComponent>();
        for (auto entity : view)
        {
            auto &base = view.get<GameObjectBaseComponent>(entity);
            if (base.isEnabledSelf == false || base.isEnableHierarchy == false)
                continue;
            auto &transform = view.get<TransformComponent>(entity);
            auto &meshFilter = view.get<MeshFilterComponent>(entity);
            auto &meshRenderer = view.get<MeshRendererComponent>(entity);

            // 如果Mesh还没有加载，尝试加载
            // FIXME: 改为只读一次，失败则不再尝试
            if (meshFilter.meshes.empty())
            {
                LOG_WARN_CORE("GameObject {0} has no mesh! try to load from ""{1}" , base.name, meshFilter.meshRes);
                meshFilter.loadMesh();
                if (meshFilter.meshes.empty())
                {
                    LOG_ERROR_CORE("GameObject {0} load mesh failed!", base.name);
                    continue;
                }
            }

            if(meshRenderer.materials.empty())
            {
                // 材质为空则使用默认的材质
                LOG_ERROR_CORE("MeshRenderer {0} has no material!", meshFilter.meshRes);
                meshRenderer.materials.emplace_back(std::make_shared<Material>());
            }

            for (auto &mesh : meshFilter.meshes)
            {
                m_renderables.emplace_back(Renderable{
                    RenderableType::Default,
                    Transform{transform.position, transform.getRotationEuler(), transform.scale},
                    mesh,
                    meshRenderer.materials[mesh.matIndex]});
            }
        }

        // 点光源
        auto pointLightView = scene->getRegistry().view<GameObjectBaseComponent, TransformComponent, PointLightComponent>();
        for (auto entity : pointLightView)
        {
            auto &base = pointLightView.get<GameObjectBaseComponent>(entity);
            if (base.isEnabledSelf == false || base.isEnableHierarchy == false)
                continue;
            auto &transform = pointLightView.get<TransformComponent>(entity);
            auto &light = pointLightView.get<PointLightComponent>(entity);

            m_pointLights.emplace_back(PointLight{
                transform.position,
                light.color,
                light.intensity});
        }

        // 方向光
        auto directionalLightView = scene->getRegistry().view<GameObjectBaseComponent, TransformComponent, DirectionalLightComponent>();
        for (auto entity : directionalLightView)
        {
            auto &base = directionalLightView.get<GameObjectBaseComponent>(entity);
            if (base.isEnabledSelf == false || base.isEnableHierarchy == false)
                continue;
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