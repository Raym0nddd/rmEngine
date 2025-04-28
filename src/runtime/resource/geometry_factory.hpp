#pragma once

#include "function/render/opengl_mesh.hpp"
#include "function/render/render_resource.hpp"

#include <vector>

namespace RMEngine
{
    class GeometryFactory
    {
    public:
        // 生成一个三角形的Mesh
        Mesh static createTriangle()
        {
            Mesh triangle;
            triangle.name = "Triangle";
            triangle.vertices = {
                {{0.0f, 0.5f, 0.0f}, {0.0f, 0.0f, 0.0f}, {0.0f, 1.0f}},
                {{-0.5f, -0.5f, 0.0f}, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f}},
                {{0.5f, -0.5f, 0.0f}, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f}}};
            triangle.indices = {0, 1, 2};
            // 创建对应的VAO和EBO
            RenderResource::getInstance().createMesh(triangle);
            return triangle;
        }

        // 生成一个四边形的Mesh
        Mesh static createQuad()
        {
            Mesh quad;
            quad.name = "Quad";
            quad.vertices = {
                {{-0.5f, 0.5f, 0.0f}, {0.0f, 0.0f, 1.0f}, {0.0f, 1.0f}},
                {{-0.5f, -0.5f, 0.0f}, {0.0f, 0.0f, 1.0f}, {1.0f, 1.0f}},
                {{0.5f, -0.5f, 0.0f}, {0.0f, 0.0f, 1.0f}, {1.0f, 1.0f}},
                {{0.5f, 0.5f, 0.0f}, {0.0f, 1.0f, 1.0f}, {1.0f, 1.0f}}};
            quad.indices = {0, 1, 2, 0, 2, 3};
            RenderResource::getInstance().createMesh(quad);
            return quad;
        }
    };
} // namespace RMEngine
