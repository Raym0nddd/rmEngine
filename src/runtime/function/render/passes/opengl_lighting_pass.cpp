#include <vector>

#include "../render_system.hpp"
#include "opengl_lighting_pass.hpp"
#include "../opengl_mesh.hpp"

#define SHADER_PATH "../../../../shader/glsl/"

namespace RMEngine
{
    void RMOpenglLightingPass::init(std::string vertexShaderName, std::string fragmentShaderName)
    {
        LOG_INFO_CORE("Init RMOpenglLightingPass");
        // 创建默认的blinn-phone Shader
        std::string shader_dir_path = SHADER_PATH;
        std::string vertex_path = shader_dir_path + vertexShaderName;
        std::string fragment_path = shader_dir_path + fragmentShaderName;
        m_current_shader.init(vertex_path.c_str(), fragment_path.c_str());
    }

    void RMOpenglLightingPass::draw()
    {
        // 开启深度测试
        glEnable(GL_DEPTH_TEST);
        auto render_camera = RenderSystem::getInstance().m_render_camera;
        // 设置光源位置
        m_current_shader.setVec3("lightPos", RenderSystem::getInstance().test_light.position);
        m_current_shader.setVec3("lightIntensity", RenderSystem::getInstance().test_light.intensity);
        
        m_current_shader.setVec3("viewPos", render_camera.getCameraPos());
        m_current_shader.setMat4("model", glm::identity<glm::mat4>());
        m_current_shader.setMat4("view", render_camera.getViewMatrix());
        m_current_shader.setMat4("projection", render_camera.getProjectiveMatrix());

        for (auto& mesh : RenderSystem::getInstance().m_draw_mesh)
        {
            // 使用pass默认的blinn_phone
            mesh.draw(m_current_shader);
        }
    }

    void RMOpenglLightingPass::clear()
    {
    }
} // namespace RMEngine