#pragma once

#include <glad/glad.h>
#include <glm/glm.hpp>
#include <vector>
#include <string>

#include "opengl_shader.hpp"

#define MAX_INFLUENCE_BONES 4

namespace RMEngine
{
    // 光源的定义暂时放在这里
    struct Light
    {
        glm::vec3 position = glm::vec3(0.0);
        glm::vec3 intensity = glm::vec3(1.0);
    };

    struct Vertex
    {
        glm::vec3 position;
        glm::vec3 normal;
        glm::vec2 tex_coords;
        // 切线和半切线
        glm::vec3 tangent = glm::vec3(0.0);
        glm::vec3 bitangent = glm::vec3(0.0);
        // 骨骼
        int m_bone_ids[MAX_INFLUENCE_BONES];
        int m_influence_weights[MAX_INFLUENCE_BONES];

        Vertex(glm::vec3 in_position,
               glm::vec3 in_normal = glm::vec3(0.0),
               glm::vec2 in_tex_coords = glm::vec2(0.0),
               glm::vec3 in_tangent = glm::vec3(0.0),
               glm::vec3 in_bitangent = glm::vec3(0.0))
        {
            position = in_position;
            normal = in_normal;
            tex_coords = in_tex_coords;
            tangent = in_tangent;
            bitangent = in_bitangent;
        }
    };

    // FIXME: 后期改为从resource层传来的资源，而不是从file中读
    struct Texture
    {
        static constexpr const char *TYPE_DIFFUSE = "texture_diffuse";
        static constexpr const char *TYPE_SPECULAR = "texture_specular";
        static constexpr const char *TYPE_NORMAL = "texture_normal";
        static constexpr const char *TYPE_HEIGHT = "texture_height";

        unsigned int id;
        // 包含：diffuse/specular/normal/height
        std::string type;
        std::string path;
    };

    class Mesh
    {
    public:
        std::vector<Vertex> vertices;
        std::vector<unsigned int> indices;
        std::vector<Texture> textures;
        unsigned int VAO;

        Mesh(std::vector<Vertex> vertices, std::vector<unsigned int> indices, std::vector<Texture> textures)
        {
            this->vertices = vertices;
            this->indices = indices;
            this->textures = textures;
            setupOpenglMesh();
        }

        ~Mesh()
        {
            // LOG_ERROR_CORE("Delete Mesh!");
            glDeleteVertexArrays(1, &VAO);
            glDeleteBuffers(1, &VBO);
            glDeleteBuffers(1, &EBO);
        }

        // 网格绘制
        void draw(RMOpenglShader &shader)
        {
            shader.use();
            // FIXME：目前暂用 texture_<type>_<num> 来设置uniform
            unsigned int diffuse_num = 1;
            unsigned int specular_num = 1;
            unsigned int normal_num = 1;
            unsigned int height_num = 1;

            for (int i = 0; i < textures.size(); i++)
            {
                glActiveTexture(GL_TEXTURE0 + i);

                std::string name, number;
                if (name == Texture::TYPE_DIFFUSE)
                    number = std::to_string(diffuse_num++);
                else if (name == Texture::TYPE_SPECULAR)
                    number = std::to_string(specular_num++);
                else if (name == Texture::TYPE_HEIGHT)
                    number = std::to_string(normal_num++);
                else if (name == Texture::TYPE_NORMAL)
                    number = std::to_string(height_num++);

                glBindTexture(GL_TEXTURE_2D, textures[i].id);
                glUniform1i(glGetUniformLocation(shader.m_programeId, (name + number).c_str()), i);
            }
            // 绘制
            glBindVertexArray(VAO);
            glDrawElements(GL_TRIANGLES, static_cast<unsigned int>(indices.size()), GL_UNSIGNED_INT, nullptr);
            // 刷新
            glBindVertexArray(0);
            glActiveTexture(GL_TEXTURE0);
        }

    private:
        unsigned int VBO;
        unsigned int EBO;

        // 设置Mesh的opengl相关设置
        void setupOpenglMesh()
        {
            // LOG_INFO_CORE("Setup Mesh!");
            glGenVertexArrays(1, &VAO);
            glGenBuffers(1, &VBO);
            glGenBuffers(1, &EBO);

            glBindVertexArray(VAO);
            glBindBuffer(GL_ARRAY_BUFFER, VBO);
            glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(Vertex), &vertices[0], GL_STATIC_DRAW);

            glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
            glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(unsigned int), &indices[0], GL_STATIC_DRAW);

            // 设置VAO属性指针
            // 顶点坐标
            glEnableVertexAttribArray(0);
            glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void *)0);
            // 顶点法线
            glEnableVertexAttribArray(1);
            glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void *)offsetof(Vertex, normal));
            // 贴图坐标
            glEnableVertexAttribArray(2);
            glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void *)offsetof(Vertex, tex_coords));
            // 顶点切线
            glEnableVertexAttribArray(3);
            glVertexAttribPointer(3, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void *)offsetof(Vertex, tangent));
            // 顶点半切线
            glEnableVertexAttribArray(4);
            glVertexAttribPointer(4, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void *)offsetof(Vertex, bitangent));
            // 骨骼ID
            glEnableVertexAttribArray(5);
            glVertexAttribPointer(5, MAX_INFLUENCE_BONES, GL_INT, GL_FALSE, sizeof(Vertex), (void *)offsetof(Vertex, m_bone_ids));
            // 骨骼权重
            glEnableVertexAttribArray(6);
            glVertexAttribPointer(6, MAX_INFLUENCE_BONES, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void *)offsetof(Vertex, m_influence_weights));

            glBindVertexArray(0);
        }
    };

} // namespace RMEngine
