#include "opengl_mesh.hpp"
#include "opengl_buffer.hpp"

namespace RMEngine
{
    const VertexAttribute& VertexFormat::getAttribute(AttributeLocation attr) const
    {
        static const VertexAttribute emptyAttribute{};
        if(!contain(attr))
            return emptyAttribute;
            
        return m_attributes.at(static_cast<int32_t>(attr));
    }

    const VertexAttributes& VertexFormat::getAttributes() const
    {
        return m_attributes;
    }

    bool VertexFormat::contain(AttributeLocation attr) const
    {
        return m_attributes.find(static_cast<int32_t>(attr)) != m_attributes.end();
    }

    bool VertexFormat::contain(std::initializer_list<AttributeLocation> attrs) const
    {
        for (auto attr : attrs)
        {
            if (!contain(attr))
            {
                return false;
            }
        }
        return true;
    }

    uint32_t VertexFormat::getStride() const
    {
        return m_stride;
    }

    VertexFormat::Builder& VertexFormat::Builder::setAttribute(AttributeLocation attr, const VertexAttribute& attribute)
    {
        m_attributes[static_cast<int32_t>(attr)] = attribute;
        return *this;
    }

    VertexFormat VertexFormat::Builder::build()
    {
        uint32_t stride = 0;
        for (const auto& [_, attribute] : m_attributes)
        {
            stride += attribute.TypeToSize();
        }
        return VertexFormat{std::move(m_attributes), stride};
    }

    VertexFormat VertexFormat::Builder::buildDefault()
    {
        int accumulateOffset = 0;
        VertexAttribute positionAttribute;
        positionAttribute.type = VertexAttribute::Type::Float3;
        positionAttribute.offset = 0;

        accumulateOffset += positionAttribute.TypeToSize();

        VertexAttribute normalAttribute;
        normalAttribute.type = VertexAttribute::Type::Float3;
        normalAttribute.offset = accumulateOffset;

        accumulateOffset += normalAttribute.TypeToSize();

        VertexAttribute uvAttribute;
        uvAttribute.type = VertexAttribute::Type::Float2;
        uvAttribute.offset = accumulateOffset;

        accumulateOffset += uvAttribute.TypeToSize();

        VertexAttribute tangentAttribute;
        tangentAttribute.type = VertexAttribute::Type::Float3;
        tangentAttribute.offset = accumulateOffset;

        accumulateOffset += tangentAttribute.TypeToSize();

        VertexAttribute bitangentAttribute;
        bitangentAttribute.type = VertexAttribute::Type::Float3;
        bitangentAttribute.offset = accumulateOffset;

        accumulateOffset += bitangentAttribute.TypeToSize();

        Builder builder;
        return builder
            .setAttribute(AttributeLocation::Position, positionAttribute)
            .setAttribute(AttributeLocation::Normal, normalAttribute)
            .setAttribute(AttributeLocation::TexCoords, uvAttribute)
            .setAttribute(AttributeLocation::Tangent, tangentAttribute)
            .setAttribute(AttributeLocation::Bitangent, bitangentAttribute)
            .build();
    }

    VertexFormat::VertexFormat(VertexAttributes attributes, uint32_t stride)
        : m_attributes(attributes), m_stride(stride)
    {
    }

} // namespace RMEngine


