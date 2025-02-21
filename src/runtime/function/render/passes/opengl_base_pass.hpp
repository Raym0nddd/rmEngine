#pragma once

#include "../opengl_shader.hpp"
#include "../opengl_manager.hpp"
#include "../opengl_texture.hpp"

#include <glad/glad.h>
#include <optional>

namespace RMEngine
{
    // opengl多边形渲染方式
    enum class PolygonMode : GLenum
    {
        Point = GL_POINT,
        Line = GL_LINE,
        Fill = GL_FILL
    };

    // opengl面裁剪设置
    enum class CullMode : GLenum
    {
        None = GL_NONE,
        Back = GL_BACK,
        Front = GL_FRONT
    };

    // 多边形深度偏移
    struct PolygonOffset
    {
        float factor {0.0f}, units {0.0f};
    }

    // 基本光栅化设置
    struct RasterizerConfig
    {
        PolygonMode polygonMode {PolygonMode::Fill};
        CullMode cullMode {CullMode::None};
        std::optional<PolygonOffset> 

    };

    // opengl比较枚举
    enum class CompareOp : GLenum
    {
        Never          = GL_NEVER,
        Less           = GL_LESS,
        Equal          = GL_EQUAL,
        LessOrEqual    = GL_LEQUAL,
        Greater        = GL_GREATER,
        NotEqual       = GL_NOTEQUAL,
        GreaterOrEqual = GL_GEQUAL,
        Always         = GL_ALWAYS
    };

    // 深度测试相关设置
    struct DepthConfig
    {
        bool useDepthTest {true};
        bool useDepthWrite {true};
        CompareOp depthCompareOp {CompareOp::Less};
    };

    // 模板测试相关设置
    struct StencilConfig
    {
        // ...
    };

    // opengl一次基本渲染过程的抽象
    class BasePass
    {
    public:
        friend class OpenglManager;

        // 目前先全部删了，后续有需要再解封
        BasePass() = default;
        ~BasePass() = default;

        BasePass& setShaderProgram(GLuint program);
        BasePass& setVAO(GLuint vao);
        BasePass& setDepthConfig(const DepthConfig&);
        BasePass& setStencilConfig(const StencilConfig&);
        BasePass& setRasterizerConfig(const RasterizerConfig&);
        BasePass& setViewport(const Rect2D& viewport);
        BasePass& setS

        // 有需要再加入其他设置
        
        void Draw();

    private:
        Rect2D m_viewport;
        std::optional<Rect2D> m_scissors;

        GLuint m_program = GL_NONE;
        GLuint m_vao = GL_NONE;

        DepthConfig m_depthconfig {};
        StencilConfig m_stencilconfig {};
        RasterizerConfig m_rasterizerconfig {};
    };
} // namespace RMEngine
