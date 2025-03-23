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
        m_registry.emplace<MeshFilterComponent>(
            obj,
            "/objects/nanosuit_reflection/nanosuit.obj");
        m_registry.emplace<MeshRendererComponent>(obj, Material());
        GameObject nanoSuit{obj, *this};

        // 测试用，渲染一个三角形
        std::vector<Mesh> triangleVertexData;
        {
            Mesh tri;
            tri.vertices = {
                // 每个 Vertex 包含 pos, normal, uv
                {{ 0.0f,  0.5f, 0.0f}, {0.0f, 0.0f, 0.0f}, {0.0f, 0.0f}},
                {{ 0.5f, -0.5f, 0.0f}, {0.0f, 0.0f, 0.0f}, {0.0f, 0.0f}},
                {{-0.5f, -0.5f, 0.0f}, {0.0f, 0.0f, 0.0f}, {0.0f, 0.0f}}
            };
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
        m_registry.emplace<MeshRendererComponent>(triangle, Material());

        // 创建方向光
        // entt::entity light = m_registry.create();
        // m_registry.emplace<GameObjectBaseComponent>(light, 1, "light");
        // m_registry.emplace<TransformComponent>(light, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(1.0f), glm::vec3(0.0f));
        // m_registry.emplace<DirectionalLightComponent>(light, glm::vec3(1.0, -1.0, -1.0), glm::vec3(1.0), glm::vec3(1.0));
        // GameObject lightObj{light, *this};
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
