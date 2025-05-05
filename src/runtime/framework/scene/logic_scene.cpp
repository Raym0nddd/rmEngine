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
        : m_name(name) {}

    void LogicScene::initRootObject()
    {
        // 创建根GO，用于存放场景的根节点
        // 根节点不被map管理，没有Id，没有Transform
        entt::entity rootEntity = m_registry.create();
        m_rootObject = std::make_shared<GameObject>(rootEntity, shared_from_this());
        m_rootObject->addComponent<GameObjectBaseComponent>(INVALID_GOBJECT_ID, "Root", true, true);
        m_rootObject->addComponent<SceneGraphComponent>(INVALID_GOBJECT_ID, std::vector<ObjectId>{});
        m_rootObject->setName(m_name);
    }

    void LogicScene::recoverRootObjectFromRegistry()
    {
        // 或许有其他更好的RootObject的恢复方式？加个Root组件？
        for (auto entity : m_registry.view<GameObjectBaseComponent, SceneGraphComponent>())
        {
            auto &baseComponent = m_registry.get<GameObjectBaseComponent>(entity);
            if (baseComponent.id == INVALID_GOBJECT_ID)
            {
                // 同步RootObject的名字
                m_rootObject = m_gameObjects[baseComponent.id];
                m_rootObject->setName(m_name);
                break;
            }
        }
    }

    void LogicScene::recoverFromRegistry()
    {
        // 恢复Go对象和对应的缓存Comp信息
        for (auto entity : m_registry.view<GameObjectBaseComponent>())
        {
            const auto &baseComp = m_registry.get<GameObjectBaseComponent>(entity);
            auto go = std::make_shared<GameObject>(entity, shared_from_this());
            m_gameObjects[baseComp.id] = go;

            // 遍历Comp，恢复Go的组件信息
            for (auto &&[id, type] : entt::resolve())
            {
                auto *storage = m_registry.storage(type.info().hash());
                if (storage && storage->contains(entity))
                {
                    go->m_components.push_back(type.info());
                }
            }
        }
    }

    void LogicScene::init()
    {
        // 初始化场景根节点
        initRootObject();
        // FIXME: 临时测试场景
        testSceneInit();

        LOG_DEBUG_CORE("LogicScene {0} init success!", m_name);
    }

    void LogicScene::tick(float deltaTime)
    {
    }

    void LogicScene::clear()
    {
        m_registry.clear();
        m_gameObjects.clear();
        m_rootObject = nullptr;
        m_selectedObject = nullptr;
    }

    void LogicScene::testSceneInit()
    {

        // 测试用，渲染一个obj模型
        // auto nanoSuit = addModel("nanosuit", "nanosuit_reflection/nanosuit.obj");

        // 测试用，渲染一个三角形
        auto triangle = addGameObject("triangle");
        triangle->addOrReplaceComponent<MeshFilterComponent>(false, "Triangle", std::vector<Mesh>());
        triangle->addOrReplaceComponent<MeshRendererComponent>(std::vector<Ptr<Material>>{std::make_shared<Material>()});
        triangle->addOrReplaceComponent<ScriptComponent>("CSharpTesting.MyPlayer");

        auto triangle1 = addGameObject("triangle_1");
        triangle1->setPosition(glm::vec3(-3.0f, 0.0f, 0.0f));
        triangle1->setRotationEuler(glm::vec3(0.0f, 45.0f, 0.0f));
        triangle1->addOrReplaceComponent<MeshFilterComponent>(false, "Triangle", std::vector<Mesh>());
        triangle1->addOrReplaceComponent<MeshRendererComponent>(std::vector<Ptr<Material>>{std::make_shared<Material>()});

        auto triangle2 = addGameObject("Quad_2");
        triangle2->setPosition(glm::vec3(1.0f, 3.0f, 3.0f));
        triangle2->setRotationEuler(glm::vec3(0.0f, 90.0f, 0.0f));
        triangle2->addOrReplaceComponent<MeshFilterComponent>(false, "Quad", std::vector<Mesh>());
        triangle2->addOrReplaceComponent<MeshRendererComponent>(std::vector<Ptr<Material>>{std::make_shared<Material>()});

        auto triangle3 = addGameObject("Quad_3");
        triangle3->setPosition(glm::vec3(3.0f, 0.0f, 0.0f));
        triangle3->setRotationEuler(glm::vec3(0.0f, 135.0f, 0.0f));
        triangle3->addOrReplaceComponent<MeshFilterComponent>(false, "Quad", std::vector<Mesh>());
        triangle3->addOrReplaceComponent<MeshRendererComponent>(std::vector<Ptr<Material>>{std::make_shared<Material>()});


        // 创建方向光
        // entt::entity dirLight = m_registry.create();
        // m_registry.emplace<GameObjectBaseComponent>(dirLight, 1, "dirLight");
        // m_registry.emplace<TransformComponent>(dirLight, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(1.0f), glm::vec3(0.0f));
        // m_registry.emplace<DirectionalLightComponent>(dirLight, glm::vec3(1.0, -1.0, -1.0), glm::vec3(1.0), glm::vec3(1.0));
        // GameObject lightObj{dirLight, *this};

        // 创建多个点光源
        // 点光源1
        auto pointLight1 = addGameObject("point_light_1");
        pointLight1->setPosition(glm::vec3(2.0f, 4.0f, -3.0f));
        pointLight1->addOrReplaceComponent<PointLightComponent>(glm::vec3(1.0f), glm::vec3(1.0f));

        // 点光源2
        auto pointLight2 = addGameObject("point_light_2");
        pointLight2->setPosition(glm::vec3(-2.0f, 3.0f, 1.0f));
        pointLight2->addOrReplaceComponent<PointLightComponent>(glm::vec3(1.0f), glm::vec3(1.0f));

        // 点光源3
        auto pointLight3 = addGameObject("point_light_3");
        pointLight3->setPosition(glm::vec3(0.0f, 2.0f, 4.0f));
        pointLight3->addOrReplaceComponent<PointLightComponent>(glm::vec3(1.0f), glm::vec3(1.0f));
    }

    Ptr<GameObject> LogicScene::getRootObject()
    {
        return m_rootObject;
    }
    void LogicScene::setSelectedObject(Ptr<GameObject> object)
    {
        if (object == nullptr)
            return;

        // 目前仅支持选中一个GO
        if (m_selectedObject != nullptr)
            m_selectedObject->setSelected(false);

        m_selectedObject = object;
        m_selectedObject->setSelected(true);
        LOG_DEBUG_CORE("Select GameObject {0}", m_selectedObject->getName());
    }
    Ptr<GameObject> LogicScene::getSelectedObject()
    {
        return m_selectedObject;
    }
    Ptr<GameObject> LogicScene::addGameObject(std::string name = "Untitled GameObject")
    {
        entt::entity entityHandle = m_registry.create();
        Ptr<GameObject> object = std::make_shared<GameObject>(entityHandle, shared_from_this());
        ObjectId id = ObjectIDAllocator::alloc();
        object->addComponent<GameObjectBaseComponent>(
            id,
            name,
            true,
            true);
        object->addComponent<TransformComponent>(
            glm::vec3(0.0f),
            glm::vec3(1.0f),
            glm::vec3(0.0f));
        object->addComponent<SceneGraphComponent>(
            INVALID_GOBJECT_ID,
            std::vector<ObjectId>{});

        m_gameObjects[id] = object;

        object->setParent(m_rootObject->getId());
        m_rootObject->addChild(object);

        return object;
    }
    void LogicScene::removeGameObject(ObjectId id)
    {
        auto go = m_gameObjects.extract(id);
        if (go.empty())
        {
            LOG_ERROR_CORE("GameObject {0} 不存在！", id);
            return;
        }
        // TODO：删除GO时，删除其所有子GO
        // 删除Go时，删除其所有组件
        // 删除Go时，删除其所有材质和纹理资源
    }

    Ptr<GameObject> LogicScene::getGameObjectById(ObjectId id) const
    {
        auto it = m_gameObjects.find(id);
        if (it != m_gameObjects.end())
            return it->second;
        return nullptr;
    }
    std::unordered_map<ObjectId, Ptr<GameObject>> &LogicScene::getGameObjects()
    {
        return m_gameObjects;
    }

    Ptr<GameObject> LogicScene::addModel(const std::string &name, const std::string &modelPath)
    {
        auto [meshes, materials] = AssimpModelLoader::loadModel(modelPath);
        auto go = addGameObject(name);
        go->addComponent<MeshFilterComponent>(true, modelPath, std::move(meshes));
        go->addComponent<MeshRendererComponent>(std::move(materials));

        return go;
    }

    bool LogicScene::save(const std::filesystem::path &path) const
    {
        auto scenePath = path.string();
        std::ofstream os(scenePath);
        if (!os.is_open())
        {
            LOG_ERROR_CORE("Failed to open file for scene: {0}", scenePath);
            return false;
        }

        // 放入局部作用域中，防止cereal括号缺失
        {
            cereal::JSONOutputArchive archive(os);
            entt::snapshot{m_registry}
                .get<entt::entity>(archive)
                .get<GameObjectBaseComponent>(archive)
                .get<TransformComponent>(archive)
                .get<SceneGraphComponent>(archive)
                .get<MeshFilterComponent>(archive)
                .get<MeshRendererComponent>(archive)
                .get<DirectionalLightComponent>(archive)
                .get<PointLightComponent>(archive);
        }
        os.close();

        return true;
    }

    bool LogicScene::load(const std::filesystem::path &path)
    {
        auto scenePath = path.string();
        std::ifstream is(scenePath);
        if (!is.is_open())
        {
            LOG_ERROR_CORE("Failed to open file for scene: {0}", scenePath);
            return false;
        }
        {
            cereal::JSONInputArchive archive(is);
            // 目前先hardcode，后续改为其他的
            entt::snapshot_loader{m_registry}
                .get<entt::entity>(archive)
                .get<GameObjectBaseComponent>(archive)
                .get<TransformComponent>(archive)
                .get<SceneGraphComponent>(archive)
                .get<MeshFilterComponent>(archive)
                .get<MeshRendererComponent>(archive)
                .get<DirectionalLightComponent>(archive)
                .get<PointLightComponent>(archive);
        }

        is.close();

        // 从文件名中获取场景名称
        auto sceneName = path.stem().string();
        m_name = sceneName;
        recoverFromRegistry();
        recoverRootObjectFromRegistry();
        return true;
    }

} // namespace RMEngine
