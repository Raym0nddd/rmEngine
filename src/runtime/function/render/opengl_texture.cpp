#include "opengl_texture.hpp"

namespace RMEngine
{
    Texture::Texture(Texture &&other) noexcept
        : m_id(other.m_id), m_type(other.m_type), m_texelFormat(other.m_texelFormat),
          m_size(other.m_size), m_depth(other.m_depth),
          m_numMipLevels(other.m_numMipLevels), m_numLayers(other.m_numLayers)
    {
        // 释放资源
        other.m_id = GL_NONE;
        other.m_type = GL_NONE;
        other.m_texelFormat = TexelFormat::UNKNOWN;
        other.m_size = {0, 0};
        other.m_depth = 0;
        other.m_numMipLevels = 0;
        other.m_numLayers = 0;
    }

    Texture &Texture::operator=(Texture &&other) noexcept
    {
        if (this != &other)
        {
            // 窃取资源
            m_id = other.m_id;
            m_type = other.m_type;
            m_texelFormat = other.m_texelFormat;
            m_size = other.m_size;
            m_depth = other.m_depth;
            m_numMipLevels = other.m_numMipLevels;
            m_numLayers = other.m_numLayers;

            // 释放资源
            other.m_id = GL_NONE;
            other.m_type = GL_NONE;
            other.m_texelFormat = TexelFormat::UNKNOWN;
            other.m_size = {0, 0};
            other.m_depth = 0;
            other.m_numMipLevels = 0;
            other.m_numLayers = 0;
        }
        return *this;
    }

    Texture::Texture(GLuint id, GLenum type, TexelFormat format, Dimension2D size, uint32_t depth, uint32_t numMipLevels, uint32_t numLayers)
        : m_id(id), m_type(type), m_texelFormat(format), m_size(size), m_depth(depth),
          m_numMipLevels(numMipLevels), m_numLayers(numLayers)
    {
    }

    GLuint Texture::getId() const
    {
        return m_id;
    }

    GLenum Texture::getType() const
    {
        return m_type;
    }

    Dimension2D Texture::getSize() const
    {
        return m_size;
    }

    uint32_t Texture::getNumMipLevels() const
    {
        return m_numMipLevels;
    }

    uint32_t Texture::getNumLayers() const
    {
        return m_numLayers;
    }

    TexelFormat Texture::getTexelFormat() const
    {
        return m_texelFormat;
    }

} // namespace RMEngine
