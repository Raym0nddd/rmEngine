#pragma once

#include <glad/glad.h>

namespace RMEngine
{
    // opengl buffer封装
    class Buffer
    {
        friend class RenderResource;
        friend class BasePass;
        
    public:
        Buffer() = default;
        Buffer(const Buffer &) = delete;
        Buffer(Buffer &&) noexcept;

        Buffer& operator=(const Buffer&) = delete;
        Buffer& operator=(Buffer&&) noexcept;

        GLsizeiptr getSize() const;
        bool isMapped() const;

    protected:
        Buffer(GLuint id, GLsizeiptr size);

        GLuint m_id {GL_NONE};
        GLsizeiptr m_size = 0;
        void* m_mappedMemory = nullptr;
    };

    // VAO封装
    class VertexBuffer : public Buffer
    {
        friend class RenderResource;

    public:
        VertexBuffer() = default;
        VertexBuffer(Buffer, GLsizei stride);

    private:
        GLsizei m_stride{0};
    };

    enum class IndexType
    {
        Unknown,
        UInt8,
        UInt16,
        UInt32
    };

    // EBO封装
    class IndexBuffer : public Buffer
    {
        friend class RenderResource;

    public:
        IndexBuffer() = default;
        IndexBuffer(Buffer, IndexType);

        IndexType getIndexType() const;
        IndexType getCapacity() const;

    private:
        IndexType m_indexType{IndexType::Unknown};
    };
} // namespace RMEngine
