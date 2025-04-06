#pragma once

#include "opengl_mesh.hpp"
#include "opengl_buffer.hpp"
#include "opengl_texture.hpp"
#include "core/base/singleton_wrapper.hpp"

#include <glad/glad.h>
#include <string>
#include <unordered_map>
#include <memory>

namespace RMEngine
{
    class Material;

    class RenderResource : public Singleton<RenderResource>
    {
    public:
        // 需要管理的资源:
        // Buffer, VAO(Mesh), ShaderProgram(Maertial), Texture2D, CubeMap...
        // Material是复合资源，包括Texture、Shader，可以先实现底层资源的管理，再管理上层资源

        GLuint getShader(const std::string &name, const std::string &vertPath, const std::string &fragPath, const std::string &geomPath);
        Texture getTexture2D(const std::string &filaName);

        // Mesh
        // 临时Mesh创建函数，后续会拓展多个CreateMesh的方式
        std::tuple<std::vector<Mesh>, std::vector<Ptr<Material>>> createModel(const std::string &objPath);
        Mesh& createMesh(Mesh& mesh);

        // VAO
        GLuint createVertexArray(const VertexAttributes &attributes);

        // Texture
        Texture createTexture2D(std::string srcPath);

        // Cubemap
        Texture createTextureCubemap(std::vector<std::string> &srcPaths);

        // Shader
        GLuint createShaderProgram(const std::string &vertPath, const std::string &fragPath, const std::string &geomPath);
        GLuint createShader(GLenum type, const std::string &srcPath);
        GLuint createShaderProgram(std::initializer_list<GLuint> shaders);

        // Buffer
        Buffer createBuffer(GLsizeiptr size, const void *data = nullptr);
        Ptr<VertexBuffer> createVertexBuffer(const Mesh &);
        Ptr<IndexBuffer> createIndexBuffer(const Mesh &);

    private:
        const std::string kResPath = "../../../../asset";

        std::unordered_map<std::string, GLuint> m_shaderCache;   // Shader名称 -> ShaderProgram
        std::unordered_map<std::string, Texture> m_textureCache; // 图片路径 -> Texture结构体（PS:目前一个Texture对象就只存储一张图，不会重复加载）
    };
} // namespace RMEngine
