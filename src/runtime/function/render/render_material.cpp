#include "render_material.hpp"
#include "render_resource.hpp"

namespace RMEngine
{
    MatProperty Material::getProperty(const std::string &name) const
    {
        auto iter = m_properties.find(name);
        if (iter == m_properties.end())
        {
            LOG_WARN_CORE("Property {0} not found in material {1}", name, m_name);
            return MatProperty();
        }
        return iter->second;
    }

    void Material::setProperty(const std::string &name, const MatProperty &property)
    {
        if (m_properties.find(name) != m_properties.end())
            LOG_WARN_CORE("Property {0} is overwritten in material {1}", name, m_name);

        m_properties[name] = property;
    }

    void Material::useMaterial(BasePass &pass) const
    {
        uint32_t textureSlot = 0;
        // 设置材质着色器
        pass.setShaderProgram(RenderResource::getInstance().getShader(m_name, m_vertPath, m_fragPath, ""));

        // 设置材质属性
        for (const auto &[name, property] : m_properties)
        {
            if (property.type == MatProperty::Type::Texture2D)
            {
                pass.setTexture2D(name, RenderResource::getInstance().getTexture2D(name, std::get<std::string>(property.value)), textureSlot++);
            }
            else if (property.type == MatProperty::Type::Int)
            {
                pass.setInt(name, std::get<int>(property.value));
            }
            else if (property.type == MatProperty::Type::Float)
            {
                pass.setFloat(name, std::get<float>(property.value));
            }
            else if (property.type == MatProperty::Type::Vector)
            {
                pass.setVec3(name, std::get<glm::vec3>(property.value));
            }
            else if (property.type == MatProperty::Type::Color)
            {
                pass.setVec4(name, std::get<glm::vec4>(property.value));
            }
        }

        // LOG_DEBUG_CORE("Material {0} used", m_name);
    }
} // namespace RMEngine
