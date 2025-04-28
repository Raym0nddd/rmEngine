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
        : m_name(name){}

    void LogicScene::initRootObject()
    {
        // 创建根GO，用于存放场景的根节点
        // 根节点不被map管理，没有Id，没有Transform
        entt::entity rootEntity = m_registry.create();
        m_rootObject = std::make_shared<GameObject>(rootEntity, shared_from_this());
        m_rootObject->addComponent<GameObjectBaseComponent>(INVALID_GOBJECT_ID, "Root", true, true);
        m_rootObject->addComponent<SceneGraphComponent>(INVALID_GOBJECT_ID, std::vector<ObjectId>{});
        m_rootObject->setName("Root");
    }

    void LogicScene::init()
    {
        // 初始化场景根节点
        initRootObject();
        // 临时测试场景
        testSceneInit();

        LOG_DEBUG_CORE("LogicScene {0} init success!", m_name);
    }

    void LogicScene::tick(float deltaTime)
    {
    }

    void LogicScene::clear(){}

    void LogicScene::testSceneInit()
    {

        // 测试用，渲染一个obj模型
        auto nanoSuit = addModel("nanosuit", "nanosuit_reflection/nanosuit.obj");

        // 测试用，渲染一个三角形
        auto triangle = addGameObject("triangle");
        triangle->addOrReplaceComponent<MeshFilterComponent>(false, "Triangle", std::vector<Mesh>());
        triangle->addOrReplaceComponent<MeshRendererComponent>(std::vector<Ptr<Material>>{std::make_shared<Material>()});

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
        if(m_selectedObject != nullptr)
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
    }

    Ptr<GameObject> LogicScene::getGameObjectById(ObjectId id) const
    {
        auto it = m_gameObjects.find(id);
        if (it != m_gameObjects.end())
            return it->second;
        return nullptr;
    }
    std::unordered_map<ObjectId, Ptr<GameObject>>& LogicScene::getGameObjects()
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

} // namespace RMEngine
