#include "opengl_buffer.hpp"
#include <utility>

namespace RMEngine
{
    Buffer::Buffer(Buffer &&other) noexcept
        : m_id(other.m_id), m_size(other.m_size), m_mappedMemory(other.m_mappedMemory)
    {
        // 释放资源
        other.m_id = GL_NONE;
        other.m_size = 0;
        other.m_mappedMemory = nullptr;
    }

    Buffer &Buffer::operator=(Buffer &&other) noexcept
    {
        if (this != &other)
        {
            // 窃取资源
            m_id = other.m_id;
            m_size = other.m_size;
            m_mappedMemory = other.m_mappedMemory;

            // 释放资源
            other.m_id = GL_NONE;
            other.m_size = 0;
            other.m_mappedMemory = nullptr;
        }
        return *this;
    }

    GLsizeiptr Buffer::getSize() const
    {
        return m_size;
    }

    bool Buffer::isMapped() const
    {
        return m_mappedMemory != nullptr;
    }

    Buffer::Buffer(GLuint id, GLsizeiptr size)
        : m_id(id), m_size(size)
    {
    }

    VertexBuffer::VertexBuffer(Buffer buffer, GLsizei stride)
        : Buffer(std::move(buffer)), m_stride(stride)
    {
    }

    IndexBuffer::IndexBuffer(Buffer buffer, IndexType type)
        : Buffer(std::move(buffer)), m_indexType(type)
    {
    }    
} // namespace RMEngine
