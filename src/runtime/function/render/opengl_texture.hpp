#pragma once

#include <string>
#include <glad/glad.h>

namespace RMEngine
{
    struct Offset2D
    {
        int x {0}, y {0};
    };

    struct Dimension2D
    {
        size_t width {0}, height {0};        
    };

    struct Rect2D
    {
        Dimension2D size;
        Offset2D offset;
    };

    // 纹理格式
    enum class TexelFormat : GLenum
    {
        UNKNOWN = GL_NONE,
        
        RED = GL_RED,
        RG = GL_RG,
        RGB = GL_RGB,
        RGBA = GL_RGBA,

        DEPTH_COMPONENT = GL_DEPTH_COMPONENT,
        DEPTH_STENCIL = GL_DEPTH_STENCIL
    };

    class Texture
    {
        friend class RenderResource;

    public:
        Texture() = default;
        Texture(const Texture&) = default;                  // 拷贝构造
        Texture(Texture&&) noexcept;                        // 移动构造
        ~Texture() = default;
        
        Texture& operator=(const Texture&) = default;       // 拷贝赋值
        Texture& operator=(Texture&&) noexcept;             // 右值赋值
        
        Texture(GLuint id, 
                GLenum type,
                TexelFormat,
                Dimension2D,
                uint32_t depth,
                uint32_t numMipLevels,
                uint32_t numLayers);
                

        GLuint getId() const;
        GLenum getType() const;
        Dimension2D getSize() const;
        uint32_t getNumMipLevels() const;
        uint32_t getNumLayers() const;
        TexelFormat getTexelFormat() const;
        
    private:
        uint32_t m_id {GL_NONE};        // opengl中加载后的id
        uint32_t m_type {GL_NONE};
        GLuint m_view {GL_NONE};
        
        Dimension2D m_size {GL_NONE};
        uint32_t m_depth {0u};
        uint32_t m_numMipLevels {1u};
        uint32_t m_numLayers {0u};

        TexelFormat m_texelFormat {TexelFormat::UNKNOWN};
    };

    // 纹理类型
    enum class TextureType : GLenum
    {
        TEXTURE_2D = GL_TEXTURE_2D,
        TEXTURE_3D = GL_TEXTURE_3D,
        TEXTURE_CUBE_MAP = GL_TEXTURE_CUBE_MAP
    };

    // 纹理边界处理方式
    enum class TextureWrap : GLenum
    {
        REPEAT = GL_REPEAT,
        MIRRORED_REPEAT = GL_MIRRORED_REPEAT,
        CLAMP_TO_EDGE = GL_CLAMP_TO_EDGE,
        CLAMP_TO_BORDER = GL_CLAMP_TO_BORDER
    };

    // 纹理过滤器
    enum class TextureFilter : GLenum
    {
        NEAREST = GL_NEAREST,
        LINEAR = GL_LINEAR,
        NEAREST_MIPMAP_NEAREST = GL_NEAREST_MIPMAP_NEAREST,
        LINEAR_MIPMAP_NEAREST = GL_LINEAR_MIPMAP_NEAREST,
        NEAREST_MIPMAP_LINEAR = GL_NEAREST_MIPMAP_LINEAR,
        LINEAR_MIPMAP_LINEAR = GL_LINEAR_MIPMAP_LINEAR
    };

    // mipmap过滤器
    enum class MipmapFilter : GLenum
    {
        NEAREST = GL_NEAREST,
        LINEAR = GL_LINEAR
    };

} // namespace RMEngine
