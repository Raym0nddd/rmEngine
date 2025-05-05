#pragma once
#include "framework/object/object_id.hpp"
#include "function/render/opengl_mesh.hpp"
#include "function/render/render_material.hpp"
#include "core/math/glm_serialize.hpp"
#include "component_manager.hpp"

#include <filesystem>
#include <glm/glm.hpp>
#include <glm/gtc/quaternion.hpp>
#include <string>
#include <memory>
#include <cstddef>
#include <cereal/cereal.hpp>
#include <cereal/types/vector.hpp>
#include <cereal/types/memory.hpp>
#include <cereal/types/string.hpp>

#define COMPONENT_REGISTER(comp) \
    static std::string getName() { return #comp; } \
    static bool registered() { \
        static bool r = []() -> bool { \
            ComponentManager::getInstance().registerComponentType<comp##Component>(#comp); \
            return true; \
        }(); \
        return r; \
    } \
    inline static const bool _reg_result = registered();

namespace RMEngine
{
    struct GameObjectBaseComponent
    {
        COMPONENT_REGISTER(GameObjectBase)

        ObjectId id;
        std::string name;
        bool isEnableHierarchy = true;
        bool isEnabledSelf = true;

        GameObjectBaseComponent() = default;
        GameObjectBaseComponent(const GameObjectBaseComponent &) = default;
        explicit GameObjectBaseComponent(
            ObjectId _id,
            const std::string &_name,
            bool _isEnableHierarchy = true,
            bool _isEnabledSelf = true)
            : id(_id), name(_name), isEnableHierarchy(_isEnableHierarchy), isEnabledSelf(_isEnabledSelf) {}

        template <class Archive>
        void serialize(Archive &archive)
        {
            archive(CEREAL_NVP(id), CEREAL_NVP(name),
                    CEREAL_NVP(isEnableHierarchy), CEREAL_NVP(isEnabledSelf));
        }
    };

    struct SceneGraphComponent
    {
        COMPONENT_REGISTER(SceneGraph)

        // 使用Id进行索引
        ObjectId parent = INVALID_GOBJECT_ID;
        std::vector<ObjectId> children = {};

        template <class Archive>
        void serialize(Archive &archive)
        {
            archive(CEREAL_NVP(parent), CEREAL_NVP(children));
        }
    };

    // TODO: 后续内部增加维护Model矩阵，提供对外get和set的接口
    struct TransformComponent
    {
        COMPONENT_REGISTER(Transform)

        glm::vec3 position{0.0f}, scale{1.0f};

        template <class Archive>
        void save(Archive &archive) const
        {
            archive(
                CEREAL_NVP(position),
                CEREAL_NVP(scale),
                CEREAL_NVP(rotationEuler));
        }

        template <class Archive>
        void load(Archive &archive)
        {
            archive(
                CEREAL_NVP(position),
                CEREAL_NVP(scale),
                CEREAL_NVP(rotationEuler));
            // 更新四元数
            m_rotation = glm::quat(glm::radians(rotationEuler));
        }

        TransformComponent() = default;
        explicit TransformComponent(
            const glm::vec3 &_position,
            const glm::vec3 &_scale,
            const glm::vec3 &_rotation = glm::vec3(0.0f))
            : position(_position), rotationEuler(_rotation), scale(_scale)
        {
            m_rotation = glm::quat(glm::radians(rotationEuler));
        }
        TransformComponent(const TransformComponent &) = default;

    private:
        glm::vec3 rotationEuler{0.0f};
        // 四元数旋转
        glm::quat m_rotation{1.0f, 0.0f, 0.0f, 0.0f};

    public:
        glm::mat4 getTransformMatrix() const
        {
            glm::mat4 model = glm::mat4(1.0f);
            model = glm::translate(model, position);
            model *= glm::mat4_cast(m_rotation); // 使用四元数进行旋转
            model = glm::scale(model, scale);
            return model;
        }

        glm::vec3 getRotationEuler() const
        {
            return rotationEuler;
        }

        void setRotationEuler(const glm::vec3 &euler)
        {
            rotationEuler = euler;
            // 将欧拉角（角度）转换为四元数
            m_rotation = glm::quat(glm::radians(euler));
        }

        glm::quat getRotation() const
        {
            return m_rotation;
        }

        void setRotation(glm::quat rotation)
        {
            m_rotation = rotation;
            // 将四元数转换为欧拉角（角度）
            rotationEuler = glm::degrees(glm::eulerAngles(rotation));
        }
    };

    // GO的Mesh数据
    struct MeshFilterComponent
    {
        COMPONENT_REGISTER(MeshFilter)

        bool fromFile = false;
        std::string meshRes = "";
        // 暂且先拥有，后续改为指针（资源管理）
        std::vector<Mesh> meshes = {};
        
        MeshFilterComponent() = default;
        MeshFilterComponent(bool fromFile, std::string meshRes, std::vector<Mesh> meshes = {});
        ~MeshFilterComponent();
        void loadMesh();
        
        template <class Archive>
        void save(Archive &archive) const
        {
            archive(CEREAL_NVP(fromFile), CEREAL_NVP(meshRes));
        }
        template <class Archive>
        void load(Archive &archive)
        {
            archive(CEREAL_NVP(fromFile), CEREAL_NVP(meshRes));
        }
    };

    // GO的渲染（材质）数据
    struct MeshRendererComponent
    {
        COMPONENT_REGISTER(MeshRenderer)

        // 暂时先拥有，后续交由资源管理器管理
        std::vector<Ptr<Material>> materials;

        template <class Archive>
        void serialize(Archive &archive)
        {
            archive(CEREAL_NVP(materials));
        }
    };

    // 光源相关组件
    struct DirectionalLightComponent
    {
        COMPONENT_REGISTER(DirectionalLight)

        glm::vec3 direction{1.0, -1.0, -1.0}, color{1.0}, intensity{1.0};

        template <class Archive>
        void serialize(Archive &archive)
        {
            archive(CEREAL_NVP(direction), CEREAL_NVP(color), CEREAL_NVP(intensity));
        }
    };

    struct PointLightComponent
    {
        COMPONENT_REGISTER(PointLight);

        glm::vec3 color{0.0}, intensity{1.0};

        // TODO：衰减相关参数

        template <class Archive>
        void serialize(Archive &archive)
        {
            archive(CEREAL_NVP(color), CEREAL_NVP(intensity));
        }
    };

    struct ScriptComponent
    {
        COMPONENT_REGISTER(Script)

        // 类名
        std::string className = "";

        ScriptComponent() = default;
        ScriptComponent(const std::string &name) : className(name) {}

        // TODO：后续加入其它字段的显示，从而支持编辑器设置字段默认值
        // ...

        template <class Archive>
        void serialize(Archive &archive)
        {
            archive(CEREAL_NVP(className));
        }
    };

} // namespace RMEngine