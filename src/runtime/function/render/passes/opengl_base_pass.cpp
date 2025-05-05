#include "opengl_base_pass.hpp"
#include "../render_scene.hpp"
#include "function/debug/debug_system.hpp"

#include <glad/glad.h>

namespace RMEngine
{
    BasePass::BasePass(bool debug)
    {
        if (debug)
        {
            // 开启Opengl调试输出
            glEnable(GL_DEBUG_OUTPUT);
            glEnable(GL_DEBUG_OUTPUT_SYNCHRONOUS);

            glDebugMessageCallback(DebugTool::openglMessageCallback, nullptr);
        }
    }

    void BasePass::configSettings()
    {
        // 设置裁剪区域
        if (m_scissors.has_value())
        {
            auto &scissor = m_scissors.value();
            glEnable(GL_SCISSOR_TEST);
            glScissor(scissor.offset.x, scissor.offset.y, scissor.size.width, scissor.size.height);
            LOG_DEBUG_CORE("Scissor Test enabled with offset {0}, {1}, size {2}, {3}", scissor.offset.x, scissor.offset.y, scissor.size.width, scissor.size.height);
        }
        else
        {
            glDisable(GL_SCISSOR_TEST);
        }

        // 设置深度测试（否则使用默认的）
        if (m_depthconfig.has_value())
        {
            auto &depthconfig = m_depthconfig.value();
            glEnable(GL_DEPTH_TEST);
            glDepthFunc(static_cast<GLenum>(depthconfig.depthCompareOp));
            glDepthMask(depthconfig.useDepthWrite);
            // LOG_DEBUG_CORE("Depth Test enabled with compareOp {0}, write {1}", static_cast<GLenum>(depthconfig.depthCompareOp), depthconfig.useDepthWrite);
        }

        // 设置模板测试
        if (m_stencilconfig.has_value())
        {
            // TODO: 暂时不实现
        }

        // 设置光栅化其它设置
        if (m_rasterizerconfig.has_value())
        {
            auto &rasterizerconfig = m_rasterizerconfig.value();
            glPolygonMode(GL_FRONT_AND_BACK, static_cast<GLenum>(rasterizerconfig.polygonMode));
            glCullFace(static_cast<GLenum>(rasterizerconfig.cullMode));
            if (rasterizerconfig.polygonOffset.has_value())
            {
                auto &polygonOffset = rasterizerconfig.polygonOffset.value();
                glEnable(GL_POLYGON_OFFSET_FILL);
                glPolygonOffset(polygonOffset.factor, polygonOffset.units);
                LOG_DEBUG_CORE("Polygon Offset enabled with factor {0}, units {1}", polygonOffset.factor, polygonOffset.units);
            }
            else
            {
                glDisable(GL_POLYGON_OFFSET_FILL);
            }
            if (rasterizerconfig.useDepthClamp)
            {
                glEnable(GL_DEPTH_CLAMP);
                LOG_DEBUG_CORE("Depth Clamp enabled");
            }
            else
            {
                glDisable(GL_DEPTH_CLAMP);
            }
            if (rasterizerconfig.useScissorTest)
            {
                glEnable(GL_SCISSOR_TEST);
                LOG_DEBUG_CORE("Scissor Test enabled");
            }
            else
            {
                glDisable(GL_SCISSOR_TEST);
            }
            if (rasterizerconfig.useMultisample)
            {
                glEnable(GL_MULTISAMPLE);
                LOG_DEBUG_CORE("Multisample enabled");
            }
            else
            {
                glDisable(GL_MULTISAMPLE);
            }
            if (rasterizerconfig.useAntialiasedLine)
            {
                glEnable(GL_LINE_SMOOTH);
                LOG_DEBUG_CORE("Line Smooth enabled");
            }
            else
            {
                glDisable(GL_LINE_SMOOTH);
            }
        }

        // 绘制基本设置
        glViewport(m_viewport.offset.x, m_viewport.offset.y, m_viewport.size.width, m_viewport.size.height);
        // LOG_DEBUG_CORE("Viewport set to {0}, {1}, {2}, {3}", m_viewport.offset.x, m_viewport.offset.y, m_viewport.size.width, m_viewport.size.height);
    }

    void BasePass::drawInner()
    {
        // 可以进行各种 Pass 执行的条件检查
        RM_ASSERT(m_programId != GL_NONE, "Shader Program not set!");
        RM_ASSERT(m_vao != GL_NONE, "VAO not set!");
        RM_ASSERT(m_vbo != GL_NONE, "VBO not set!");

        glVertexArrayVertexBuffer(m_vao, 0, m_vbo, 0, sizeof(Vertex));

        glBindVertexArray(m_vao);
        if (m_ibo != GL_NONE)
        {
            glVertexArrayElementBuffer(m_vao, m_ibo);
            glDrawElements(GL_TRIANGLES, m_elementCount, GL_UNSIGNED_INT, nullptr);
        }
        else
        {
            glDrawArrays(GL_TRIANGLES, 0, m_vertexCount);
        }
        glBindVertexArray(0);
    }

    void BasePass::draw(RenderScene &renderScene)
    {
        configSettings();

        auto renderables = renderScene.getRenderables();
        // 渲染每一个Renderable
        for (auto &renderable : renderables)
        {
            renderable.material->useMaterial(*this);

            // 设置模型矩阵
            setMat4("model", renderable.transform.getModelMatrix());
            // setTransform(glm::mat4(1.0f));
            setMesh(renderable.mesh);

            // 执行条件检查并进行绘制
            drawInner();
        }
    }
} // namespace RMEngine
