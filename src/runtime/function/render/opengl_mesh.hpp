#pragma once

#include <glad/glad.h>
#include <glm/glm.hpp>
#include <vector>
#include <string>

#include "opengl_shader.hpp"
#include "opengl_buffer.hpp"

#define MAX_INFLUENCE_BONES 4

namespace RMEngine
{
    // 光源的定义暂时放在这里
    struct PointLight
    {
        glm::vec3 position {0.0}, intensity {1.0};
    };
    struct DirectionalLight
    {
        glm::vec3 direction {0.0, 0.0, -1.0}, intensity {1.0};
    };

    struct Vertex
    {
        glm::vec3 position;
        glm::vec3 normal;
        glm::vec2 tex_coords;
        // 切线和半切线
        glm::vec3 tangent {0.0};
        glm::vec3 bitangent {0.0};

        // 用于 picking pass 的属性
        int EntityID = -1;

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

    struct Mesh
    {
        std::vector<Vertex> vertices;
        std::vector<uint32_t> indices;

        // tips：不太明白为什么要指针，比较VertexBuffer本身不含内存，更像是“描述符”
        std::shared_ptr<VertexBuffer> VertBuffe = nullptr;
        std::shared_ptr<IndexBuffer> IdxBuffer = nullptr;
    };

} // namespace RMEngine
