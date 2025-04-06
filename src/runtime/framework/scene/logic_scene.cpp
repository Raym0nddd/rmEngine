#include "logic_scene.hpp"
#include "../object/object.hpp"
#include "../component/component.hpp"
#include "resource/res_loader/assimp_model_loader.hpp"
#include "function/render/render_resource.hpp"

#include <entt/entt.hpp>
#include <filesystem>

namespace RMEngine
{
    LogicScene::LogicScene(const std::string &name)
        : m_name(name)
    {
    }

    void LogicScene::testSceneInit()
    {

        // 测试用，渲染一个obj模型
        entt::entity obj = m_registry.create();
        m_registry.emplace<GameObjectBaseComponent>(obj, 0, "nanosuit");
        m_registry.emplace<TransformComponent>(obj, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(1.0f), glm::vec3(0.0f));
        m_registry.emplace<MeshFilterComponent>(obj,
                                                "/objects/nanosuit_reflection/nanosuit.obj",
                                                std::vector<Mesh>());
        m_registry.emplace<MeshRendererComponent>(obj, std::vector<Ptr<Material>>());
        GameObject nanoSuit{obj, *this};

        // 测试用，渲染一个三角形
        std::vector<Mesh> triangleVertexData;
        {
            Mesh tri;
            tri.name = "triangle";
            tri.vertices = {
                // 每个 Vertex 包含 pos, normal, uv
                {{0.0f, 0.5f, 0.0f}, {0.0f, 0.0f, 0.0f}, {0.0f, 0.0f}},
                {{0.5f, -0.5f, 0.0f}, {0.0f, 0.0f, 0.0f}, {0.0f, 0.0f}},
                {{-0.5f, -0.5f, 0.0f}, {0.0f, 0.0f, 0.0f}, {0.0f, 0.0f}}};
            tri.indices = {0, 1, 2};
            RenderResource::getInstance().createMesh(tri);
            triangleVertexData.push_back(tri);
        }
        entt::entity triangle = m_registry.create();
        m_registry.emplace<GameObjectBaseComponent>(triangle, 1, "triangle");
        m_registry.emplace<TransformComponent>(triangle, glm::vec3(0.0f), glm::vec3(1.0f), glm::vec3(1.0f));
        m_registry.emplace<MeshFilterComponent>(
            triangle,
            "",
            triangleVertexData);
        m_registry.emplace<MeshRendererComponent>(
            triangle,
            std::vector<Ptr<Material>>{std::make_shared<Material>()});

        // 创建方向光
        // entt::entity dirLight = m_registry.create();
        // m_registry.emplace<GameObjectBaseComponent>(dirLight, 1, "dirLight");
        // m_registry.emplace<TransformComponent>(dirLight, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(1.0f), glm::vec3(0.0f));
        // m_registry.emplace<DirectionalLightComponent>(dirLight, glm::vec3(1.0, -1.0, -1.0), glm::vec3(1.0), glm::vec3(1.0));
        // GameObject lightObj{dirLight, *this};

        // 创建多个点光源
        // 点光源1
        entt::entity pointLight1 = m_registry.create();
        m_registry.emplace<GameObjectBaseComponent>(pointLight1, 1, "point_light_1");
        m_registry.emplace<TransformComponent>(pointLight1, glm::vec3(2.0f, 4.0f, -3.0f), glm::vec3(1.0f), glm::vec3(0.0f));
        m_registry.emplace<PointLightComponent>(pointLight1, glm::vec3(1.0f), glm::vec3(1.0f));
        GameObject pointLightObj1{pointLight1, *this};

        // 点光源2
        entt::entity pointLight2 = m_registry.create();
        m_registry.emplace<GameObjectBaseComponent>(pointLight2, 1, "point_light_2");
        m_registry.emplace<TransformComponent>(pointLight2, glm::vec3(-2.0f, 3.0f, 1.0f), glm::vec3(1.0f), glm::vec3(0.0f));
        m_registry.emplace<PointLightComponent>(pointLight2, glm::vec3(1.0f), glm::vec3(1.0f));
        GameObject pointLightObj2{pointLight2, *this};

        // 点光源3
        entt::entity pointLight3 = m_registry.create();
        m_registry.emplace<GameObjectBaseComponent>(pointLight3, 1, "point_light_3");
        m_registry.emplace<TransformComponent>(pointLight3, glm::vec3(0.0f, 2.0f, 4.0f), glm::vec3(1.0f), glm::vec3(0.0f));
        m_registry.emplace<PointLightComponent>(pointLight3, glm::vec3(1.0f), glm::vec3(1.0f));
        GameObject pointLightObj3{pointLight3, *this};


    }

    void LogicScene::init()
    {
        // 临时测试场景
        testSceneInit();
        LOG_DEBUG_CORE("LogicScene {0} init success!", m_name);
    }

    void LogicScene::tick(float deltaTime)
    {
    }

    void LogicScene::clear()
    {
    }
} // namespace RMEngine
