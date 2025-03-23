#pragma once

#include "passes/opengl_base_pass.hpp"

#include <cereal/cereal.hpp>
#include <unordered_map>
#include <string>
#include <variant>
#include <glm/glm.hpp>
#include <cereal/types/variant.hpp>
#include <cereal/types/string.hpp>
#include <cereal/types/vector.hpp>
#include <cereal/types/unordered_map.hpp>

namespace RMEngine
{
    struct MatProperty
    {
        enum class Type
        {
            Int,
            Float,
            Vector,
            Color,
            Texture2D, // 存取对应Texture的路径
        };
        inline static std::unordered_map<Type, std::string> Type2Str{
            {Type::Int, "Int"},
            {Type::Float, "Float"},
            {Type::Vector, "Vector"},
            {Type::Color, "Color"},
            {Type::Texture2D, "Texture2D"},
        };

        std::string name;
        Type type;
        std::variant<int, float, glm::vec3, glm::vec4, std::string> value;
        // union ValueUnion
        // {
        //     int i;
        //     float f;
        //     glm::vec4 v;
        //     std::string texturePath;
        // } value;

        template <class Archive>
        void serialize(Archive &archive)
        {
            archive(CEREAL_NVP(name),
                    cereal::make_nvp("type", Type2Str.at(type)));
            switch (type)
            {
            case Type::Int:
                archive(CEREAL_NVP(std::get<int>(value)));
                break;
            case Type::Float:
                archive(CEREAL_NVP(std::get<float>(value)));
                break;
            case Type::Vector:
                archive(CEREAL_NVP(std::get<glm::vec3>(value)));
                break;
            case Type::Color:
                archive(CEREAL_NVP(std::get<glm::vec4>(value)));
                break;
            case Type::Texture2D:
                archive(CEREAL_NVP(std::get<std::string>(value)));
                break;
            }
        }
    };

    // 物体挂载的材质
    // TODO：后续的pbr或者blinn-phong材质，或者用户自定义可以继承这个类
    class Material
    {
    public:
        enum class RenderQueue
        {
            Opaque,
            Transparent,
        };

        Material() = default;
        ~Material() = default;

        MatProperty getProperty(const std::string &name) const;
        void setProperty(const std::string &name, const MatProperty &property);

        void useMaterial(BasePass&) const;

    private:
        std::string m_name = "DefaultMaterial";
        std::unordered_map<std::string, MatProperty> m_properties;

        // 着色器路径
        std::string m_vertPath = "default.vs";
        std::string m_fragPath = "default.fs";

        RenderQueue renderQueue = RenderQueue::Opaque;
    };
} // namespace RMEngine
