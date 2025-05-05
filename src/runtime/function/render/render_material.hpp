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
        enum class Type : uint8_t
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

        template <class Archive>
        void save(Archive &archive) const
        {
            archive(CEREAL_NVP(name),
                    cereal::make_nvp("type", Type2Str.at(type)));
            switch (type)
            {
            case Type::Int:
                archive(cereal::make_nvp("value", std::get<int>(value)));
                break;
            case Type::Float:
                archive(cereal::make_nvp("value", std::get<float>(value)));
                break;
            case Type::Vector:
                archive(cereal::make_nvp("value", std::get<glm::vec3>(value)));
                break;
            case Type::Color:
                archive(cereal::make_nvp("value", std::get<glm::vec4>(value)));
                break;
            case Type::Texture2D:
                archive(cereal::make_nvp("value", std::get<std::string>(value)));
                break;
            }
        }

        template <class Archive>
        void load(Archive &archive)
        {
            std::string typeStr;
            archive(CEREAL_NVP(name),
                    cereal::make_nvp("type", typeStr));

            // 将字符串转回枚举
            bool typeFound = false;
            for (const auto &pair : Type2Str)
            {
                if (pair.second == typeStr)
                {
                    type = pair.first;
                    typeFound = true;
                    break;
                }
            }

            if (!typeFound)
            {
                // 处理错误情况
                RM_ASSERT(false, "[MatProperty-load] Unknown type string: {0}", typeStr);
            }

            // 根据类型加载值
            switch (type)
            {
            case Type::Int:
            {
                int val;
                archive(cereal::make_nvp("value", val));
                value = val;
            }
            break;
            case Type::Float:
            {
                float val;
                archive(cereal::make_nvp("value", val));
                value = val;
            }
            break;
            case Type::Vector:
            {
                glm::vec3 val;
                archive(cereal::make_nvp("value", val));
                value = val;
            }
            break;
            case Type::Color:
            {
                glm::vec4 val;
                archive(cereal::make_nvp("value", val));
                value = val;
            }
            break;
            case Type::Texture2D:
            {
                std::string val;
                archive(cereal::make_nvp("value", val));
                value = val;
            }
            break;
            }
        }
    };

    // 物体挂载的材质
    // TODO：后续的pbr或者blinn-phong材质，或者用户自定义可以继承这个类
    class Material
    {
    public:
        enum class RenderQueue : uint8_t
        {
            Opaque = 0,
            Transparent,
        };

        Material() = default;
        virtual ~Material() = default;

        MatProperty getProperty(const std::string &name) const;
        void setProperty(const std::string &name, const MatProperty &property);

        virtual void useMaterial(BasePass &) const;

        // 序列化和反序列化
        template <class Archive>
        void serialize(Archive &archive)
        {
            archive(CEREAL_NVP(m_name), CEREAL_NVP(m_properties),
                CEREAL_NVP(m_vertPath), CEREAL_NVP(m_fragPath),
                CEREAL_NVP(renderQueue));
        }

    protected:
        std::string m_name = "DefaultMaterial";
        std::unordered_map<std::string, MatProperty> m_properties;

        // 着色器路径
        std::string m_vertPath = "default.vs";
        std::string m_fragPath = "default.fs";

        RenderQueue renderQueue = RenderQueue::Opaque;
    };
} // namespace RMEngine
