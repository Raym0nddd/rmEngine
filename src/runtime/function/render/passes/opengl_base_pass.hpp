#pragma once

#include "../opengl_mesh.hpp"
#include "../opengl_texture.hpp"
#include "core/base/marco.hpp"

#include <glm/glm.hpp>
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
        float factor{0.0f}, units{0.0f};
    };

    // 基本光栅化设置
    struct RasterizerConfig
    {
        PolygonMode polygonMode{PolygonMode::Fill};
        CullMode cullMode{CullMode::None};
        std::optional<PolygonOffset> polygonOffset;
        bool useDepthClamp{false};
        bool useScissorTest{false};
        bool useMultisample{false};
        bool useAntialiasedLine{false};
    };

    // opengl比较枚举
    enum class CompareOp : GLenum
    {
        Never = GL_NEVER,
        Less = GL_LESS,
        Equal = GL_EQUAL,
        LessOrEqual = GL_LEQUAL,
        Greater = GL_GREATER,
        NotEqual = GL_NOTEQUAL,
        GreaterOrEqual = GL_GEQUAL,
        Always = GL_ALWAYS
    };

    // 深度测试相关设置
    struct DepthConfig
    {
        bool useDepthTest{true};
        bool useDepthWrite{true};
        CompareOp depthCompareOp{CompareOp::Less};
    };

    // 模板测试相关设置
    struct StencilConfig
    {
        // ...
    };

    // 前向声明
    class RenderScene;
    class Mesh;
    struct Vertex;
    struct Rect2D;

    // opengl一次基本渲染过程的抽象
    class BasePass
    {
    public:
        friend class RenderSystem;
        
        // 目前先全部删了，后续有需要再解封
        BasePass() = default;
        ~BasePass() = default;
        
        BasePass &setMesh(const Mesh &mesh)
        {
            setVAO(mesh.vao);
            setIBO(mesh.idxBuffer->m_id);
            setVBO(mesh.vertexBuffer->m_id);

            m_vertexCount = mesh.vertices.size();
            m_elementCount = mesh.indices.size();

            return *this;
        }
        BasePass& setTransform(glm::mat4& model)
        {
            setMat4("model", model);
            return *this;
        }
        virtual void draw(RenderScene &);

#pragma region Pass基本设置，以及Uniform的相关接口
        // Pass基本设置
        BasePass &setShaderProgram(GLuint program)
        {
            m_programId = program;
            glUseProgram(m_programId);
            return *this;
        }
        BasePass &setVAO(GLuint vao)
        {
            m_vao = vao;
            return *this;
        }
        BasePass &setIBO(GLuint ibo)
        {
            m_ibo = ibo;
            return *this;
        }
        // 设置存储顶点数据的VBO（必须先设置了对应vao）
        BasePass &setVBO(GLuint vbo)
        {
            m_vbo = vbo;
            return *this;
        }

        BasePass &setTexture2D(const std::string &name, const Texture &texture, const int textureSlot)
        {
            glBindTextureUnit(textureSlot, texture.getId());
            glUniform1i(glGetUniformLocation(m_programId, name.c_str()), textureSlot);
            return *this;
        }

        BasePass &setDepthConfig(const DepthConfig &depthconfig)
        {
            m_depthconfig = depthconfig;
            return *this;
        }
        BasePass &setStencilConfig(const StencilConfig &stencilconfig)
        {
            m_stencilconfig = stencilconfig;
            return *this;
        }
        BasePass &setRasterizerConfig(const RasterizerConfig &rasterizerconfig)
        {
            m_rasterizerconfig = rasterizerconfig;
            return *this;
        }
        BasePass &setViewport(const Rect2D &viewport)
        {
            m_viewport = viewport;
            return *this;
        }

        // Uniform设置
        inline BasePass &setBool(const std::string name, bool val)
        {
            glUniform1i(glGetUniformLocation(m_programId, name.c_str()), val);
            return *this;
        }
        inline BasePass &setInt(const std::string name, int val)
        {
            glUniform1i(glGetUniformLocation(m_programId, name.c_str()), val);
            return *this;
        }
        inline BasePass &setFloat(const std::string name, float val)
        {
            glUniform1f(glGetUniformLocation(m_programId, name.c_str()), val);
            return *this;
        }
        inline BasePass &setVec2(const std::string name, const glm::vec2 &val)
        {
            glUniform2fv(glGetUniformLocation(m_programId, name.c_str()), 1, &val[0]);
            return *this;
        }
        inline BasePass &setVec2(const std::string name, float x, float y)
        {
            glUniform2f(glGetUniformLocation(m_programId, name.c_str()), x, y);
            return *this;
        }
        inline BasePass &setVec3(const std::string name, const glm::vec3 &val)
        {
            glUniform3fv(glGetUniformLocation(m_programId, name.c_str()), 1, &val[0]);
            return *this;
        }
        inline BasePass &setVec3(const std::string name, float x, float y, float z)
        {
            glUniform3f(glGetUniformLocation(m_programId, name.c_str()), x, y, z);
            return *this;
        }
        inline BasePass &setVec4(const std::string name, const glm::vec4 val)
        {
            glUniform4fv(glGetUniformLocation(m_programId, name.c_str()), 1, &val[0]);
            return *this;
        }
        inline BasePass &setVec4(const std::string name, float x, float y, float z, float w)
        {
            glUniform4f(glGetUniformLocation(m_programId, name.c_str()), x, y, z, w);
            return *this;
        }
        inline BasePass &setMat2(const std::string name, glm::mat2 &mat)
        {
            glUniformMatrix2fv(glGetUniformLocation(m_programId, name.c_str()), 1, GL_FALSE, &mat[0][0]);
            return *this;
        }
        inline BasePass &setMat3(const std::string name, glm::mat3 &mat)
        {
            glUniformMatrix3fv(glGetUniformLocation(m_programId, name.c_str()), 1, GL_FALSE, &mat[0][0]);
            return *this;
        }
        inline BasePass &setMat4(const std::string name, glm::mat4 &mat)
        {
            glUniformMatrix4fv(glGetUniformLocation(m_programId, name.c_str()), 1, GL_FALSE, &mat[0][0]);
            return *this;
        }
#pragma endregion

    protected:
        Rect2D m_viewport;
        std::optional<Rect2D> m_scissors;

        GLuint m_programId = GL_NONE;
        GLuint m_vao = GL_NONE;
        GLuint m_vbo = GL_NONE;
        GLuint m_ibo = GL_NONE;

        uint32_t m_vertexCount = 0;
        uint32_t m_elementCount = 0;

        std::optional<DepthConfig> m_depthconfig{};
        std::optional<StencilConfig> m_stencilconfig{};
        std::optional<RasterizerConfig> m_rasterizerconfig{};

        virtual void drawInner();
        virtual void configSettings();
    };
} // namespace RMEngine
