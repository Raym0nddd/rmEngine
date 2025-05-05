#pragma once
#include "opengl_buffer.hpp"
#include "core/base/macro.hpp"

#include <glad/glad.h>
#include <glm/glm.hpp>
#include <vector>
#include <string>
#include <cstdint>
#include <cstddef>
#include <initializer_list>
#include <map>
#include <memory>
#include <tuple>


namespace RMEngine
{
#pragma region VAO encapsulation
    // 顶点属性的 index 抽象
    // 注意：需要与vs中的location对应！
    enum class AttributeLocation
    {
        Position = 0,
        Normal,
        TexCoords,
        Tangent,
        Bitangent,
        // EntityId,
    };

    // VAO属性 Pointer 描述类
    struct VertexAttribute
    {
        enum class Type
        {
            Float = 0,
            Float2,
            Float3,
            Float4,

            Int,
            Int4,

            UByte4_Norm,
        };

        Type type;
        int32_t offset;

        // 顶点属性Pointer的类型 -> OpenGL设置参数
        std::tuple<GLenum, GLint, GLboolean> TypeToGlSetting() const
        {
            switch (type)
            {
            case Type::Float:
                return {GL_FLOAT, 1, GL_FALSE};
            case Type::Float2:
                return {GL_FLOAT, 2, GL_FALSE};
            case Type::Float3:
                return {GL_FLOAT, 3, GL_FALSE};
            case Type::Float4:
                return {GL_FLOAT, 4, GL_FALSE};
            case Type::Int:
                return {GL_INT, 1, GL_FALSE};
            case Type::Int4:
                return {GL_INT, 4, GL_FALSE};
            case Type::UByte4_Norm:
                return {GL_UNSIGNED_BYTE, 4, GL_TRUE};
            default:
                return {GL_INVALID_INDEX, 0, GL_FALSE};
            }
        }

        // 顶点属性Pointer的类型 -> 具体内存大小
        uint32_t TypeToSize() const
        {
            switch (type)
            {
            case Type::Float:
                return sizeof(GLfloat);
            case Type::Float2:
                return 2 * sizeof(GLfloat);
            case Type::Float3:
                return 3 * sizeof(GLfloat);
            case Type::Float4:
                return 4 * sizeof(GLfloat);
            case Type::Int:
                return sizeof(GLint);
            case Type::Int4:
                return 4 * sizeof(GLint);
            case Type::UByte4_Norm:
                return 4 * sizeof(GLubyte);
            default:
                return 0;
            }
        }
    };

    using VertexAttributes = std::map<int32_t, VertexAttribute>;

    // VAO 数据格式描述类
    // TODO：后期可以通过 attribute 的 hash attribute资源（VAO）复用
    class VertexFormat
    {
    public:
        VertexFormat() = delete;
        VertexFormat(const VertexFormat &) = delete;
        VertexFormat(VertexFormat &&) noexcept = default;
        ~VertexFormat() = default;

        VertexFormat &operator=(const VertexFormat &) = delete;
        VertexFormat &operator=(VertexFormat &&) = delete;

        const VertexAttribute& getAttribute(AttributeLocation) const;
        const VertexAttributes& getAttributes() const;
        bool contain(AttributeLocation) const;
        bool contain(std::initializer_list<AttributeLocation>) const;
        uint32_t getStride() const;

        // 建造者模式（Builder）
        class Builder
        {
        public:
            Builder() = default;
            ~Builder() = default;
            Builder(const Builder &) = delete;
            Builder(Builder &&) = delete;

            Builder &operator=(const Builder &) = delete;
            Builder &operator=(Builder &&) = delete;

            // 支持逐步地构造 VertexFormat 对象
            // 返回自身，支持 “链式调用”
            Builder &setAttribute(AttributeLocation, const VertexAttribute &);
            VertexFormat build();

            // 默认 VertesFormat 构造函数
            static VertexFormat buildDefault();

        private:
            VertexAttributes m_attributes;
        };
    private:
        // 提供给 Builder 调用的构造函数
        VertexFormat(VertexAttributes, uint32_t stride);

        const VertexAttributes m_attributes;
        const uint32_t m_stride{0};
    };
#pragma endregion

    struct Vertex
    {
        glm::vec3 position;
        glm::vec3 normal;
        glm::vec2 uv;
        // 切线和半切线
        glm::vec3 tangent{0.0};
        glm::vec3 bitangent{0.0};

        // 用于 picking pass 的属性
        // int EntityID = -1;

        Vertex() = default;
        Vertex(glm::vec3 in_position,
               glm::vec3 in_normal = glm::vec3(0.0),
               glm::vec2 in_tex_coords = glm::vec2(0.0),
               glm::vec3 in_tangent = glm::vec3(0.0),
               glm::vec3 in_bitangent = glm::vec3(0.0))
        {
            position = in_position;
            normal = in_normal;
            uv = in_tex_coords;
            tangent = in_tangent;
            bitangent = in_bitangent;
        }
    };

    struct Mesh
    {
        std::string name = "Untitled Mesh";
        uint32_t matIndex = 0;

        std::vector<Vertex> vertices;
        std::vector<uint32_t> indices;

        // VAO和EBO对象
        GLuint vao {GL_NONE};
        Ptr<VertexBuffer> vertexBuffer {nullptr};
        Ptr<IndexBuffer> idxBuffer {nullptr};
    };

} // namespace RMEngine
