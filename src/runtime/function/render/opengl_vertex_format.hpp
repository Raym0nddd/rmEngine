#pragma once

#include <cstdint>
#include <cstddef>
#include <initializer_list>
#include <map>
#include <memory>

namespace RMEngine
{
    // 顶点属性的 index 抽象
    // 注意：需要与vs中的location对应！
    enum class AttributeLocation
    {
        Position = 0,
        Normal,
        TexCoords,
        EntityId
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

        Type attrType;
        int32_t offset;
    };
    
    using VertexAttributes = std::map<int32_t, VertexAttribute>;
    // 顶点属性Pointer的类型 -> 具体内存大小
    uint32_t getSize(VertexAttribute::Type);

    // VAO 数据格式描述类
    // TODO：雪豹中这里通过 hash attribute 实现资源复用
    class VertexFormat
    {
    public:
        VertexFormat() = delete;
        VertexFormat(const VertexFormat&) = delete;
        VertexFormat(VertexFormat&&) noexcept = default;
        ~VertexFormat() = default;

        VertexFormat& operator=(const VertexFormat&) = delete;
        VertexFormat& operator=(VertexFormat&&) = delete;

        const VertexAttributes& getAttributes(AttributeLocation) const;
        bool contain(AttributeLocation) const;
        bool contain(std::initializer_list<AttributeLocation>) const;
        uint32_t getStride() const;

        // 建造者模式（Builder）
        class Builder
        {
        public:
            Builder() = default;
            ~Builder() = default;
            Builder(const Builder&) = delete;
            Builder(Builder&&) = delete;

            Builder& operator=(const Builder&) = delete;
            Builder& operator=(Builder&&) = delete;

            // 支持逐步地构造 VertexFormat 对象
            // 返回自身，支持 “链式调用”
            Builder& setAttribute(AttributeLocation, const VertexAttribute&);
            std::shared_ptr<VertexFormat> build();

            // 默认 VertesFormat 构造函数
            static std::shared_ptr<VertexFormat> buildDefault();

        private:
            VertexAttributes m_attributes;
        };
    
        // 用于资源管理的 hash 函数
        std::size_t getHash() const;

    private:
        // 提供给 Builder 调用的构造函数
        VertexFormat(std::size_t hash, VertexAttributes, uint32_t stride);

        const std::size_t m_hash {0u};
        const VertexAttributes m_attributes;
        const uint32_t m_stride {0};
    };
} // namespace RMEngine
