#include "render_resource.hpp"
#include "resource/res_loader/assimp_model_loader.hpp"
#include "resource/asset_manager.hpp"
#include "core/base/macro.hpp"

#include <filesystem>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <tuple>
#define STB_IMAGE_IMPLEMENTATION
#include <stb/stb_image.h>

namespace RMEngine
{
    class Material;

    GLuint RenderResource::getShader(const std::string &name, const std::string &vertName, const std::string &fragName, const std::string &geomName = "")
    {
        if (m_shaderCache.find(name) != m_shaderCache.end())
        {
            // LOG_DEBUG_CORE("Shader {0} cached, get it directly", name);
            return m_shaderCache[name];
        }

        auto vertFullPath = AssetManager::getInstance().getAssetPath(AssetType::ShaderProgram, vertName);
        auto fragFullPath = AssetManager::getInstance().getAssetPath(AssetType::ShaderProgram, fragName);
        auto geomFullPath = geomName.empty() ? "" : AssetManager::getInstance().getAssetPath(AssetType::ShaderProgram, geomName);

        GLuint shaderProgram = createShaderProgram(
            vertFullPath,
            fragFullPath,
            geomFullPath);

        m_shaderCache[name] = shaderProgram;
        LOG_DEBUG_CORE("Shader {0} created", name);
        return shaderProgram;
    }

    // 获取纹理（目前只支持2D纹理）
    Texture RenderResource::getTexture2D(const std::string &fileName)
    {
        if (m_textureCache.find(fileName) != m_textureCache.end())
        {
            // LOG_DEBUG_CORE("Texture {0} cached, use it directly", name);
            return m_textureCache[fileName];
        }

        // TODO: 去默认的texture路径下寻找，后续可以加载为遍历寻找子文件夹
        auto texturePath = AssetManager::getInstance().getAssetPath(AssetType::Texture2D, fileName);
        Texture texture = createTexture2D(texturePath);
        m_textureCache[fileName] = texture;
        LOG_DEBUG_CORE("Texture {0} created", fileName);
        return texture;
    }

    // 传入Vertex数据，初始化Mesh的VAO和EBO
    Mesh &RenderResource::createMesh(Mesh &mesh)
    {
        // 创建VAO和EBO
        VertexFormat vertexFormat = VertexFormat::Builder::buildDefault();
        mesh.vao = createVertexArray(vertexFormat.getAttributes());
        mesh.vertexBuffer = createVertexBuffer(mesh);
        if (mesh.indices.size() > 0)
        {
            mesh.idxBuffer = createIndexBuffer(mesh);
        }

        return mesh;
    }

    void RenderResource::destroyMesh(Mesh &mesh)
    {
        glDeleteVertexArrays(1, &mesh.vao);
        glDeleteBuffers(1, &mesh.vertexBuffer->m_id);
        LOG_DEBUG_CORE("Mesh with vao {0} deleted, vertex buffer {1} deleted",
                       mesh.vao, mesh.vertexBuffer->m_id);

        if (mesh.idxBuffer->m_id != 0)
        {
            glDeleteBuffers(1, &mesh.idxBuffer->m_id);
            LOG_DEBUG_CORE("Mesh with index buffer {0} deleted", mesh.idxBuffer->m_id);
        }
    }

    Buffer RenderResource::createBuffer(GLsizeiptr size, const void *data)
    {
        GLuint bufferId;
        glCreateBuffers(1, &bufferId);
        glNamedBufferStorage(bufferId, size, data, GL_DYNAMIC_STORAGE_BIT);

        LOG_DEBUG_CORE("Buffer created with size {0}", size);

        return {bufferId, size};
    }

    // 创建顶点缓冲区
    Ptr<VertexBuffer> RenderResource::createVertexBuffer(const Mesh &mesh)
    {
        auto vertexBuffer = createBuffer(mesh.vertices.size() * sizeof(Vertex), mesh.vertices.data());

        LOG_DEBUG_CORE("VertexBuffer created with {0} vertecies, with size {1}, totally {2}",
                       mesh.vertices.size(), sizeof(Vertex), mesh.vertices.size() * sizeof(Vertex));
        return std::make_shared<VertexBuffer>(std::move(vertexBuffer), static_cast<GLsizei>(sizeof(Vertex)));
    }
    // 创建索引缓冲区
    Ptr<IndexBuffer> RenderResource::createIndexBuffer(const Mesh &mesh)
    {
        auto indexBuffer = createBuffer(mesh.indices.size() * sizeof(uint32_t), mesh.indices.data());

        LOG_DEBUG_CORE("IndexBuffer created with {0} indices, with size {1}, totally {2}",
                       mesh.indices.size(), sizeof(uint32_t), mesh.indices.size() * sizeof(uint32_t));
        return std::make_shared<IndexBuffer>(std::move(indexBuffer), IndexType::UInt32);
    }

    // 创建VAO（后续可以根据VertexAttributes进行复用，改为返回指针即可）
    GLuint RenderResource::createVertexArray(const VertexAttributes &attributes)
    {
        GLuint vao;
        glCreateVertexArrays(1, &vao);

        for (const auto &attribute : attributes)
        {
            const auto [location, attr] = attribute;
            const auto [type, size, normalized] = attr.TypeToGlSetting();
            glEnableVertexArrayAttrib(vao, location);
            glVertexArrayAttribFormat(vao, location, size, type, normalized, attr.offset);
            glVertexArrayAttribBinding(vao, location, 0);
        }

        LOG_DEBUG_CORE("VAO {0} created with {1} attributes", vao, attributes.size());
        return vao;
    }

    // 创建 2D 纹理
    Texture RenderResource::createTexture2D(std::string srcPath)
    {
        int width, height, channels;
        unsigned char *data = stbi_load(srcPath.c_str(), &width, &height, &channels, 0);
        if (!data)
        {
            LOG_ERROR_CORE("Failed to load texture: {0}", srcPath);
            return {};
        }

        GLuint textureId;
        // 创建Texture对象并分配内存
        glCreateTextures(GL_TEXTURE_2D, 1, &textureId);
        glTextureStorage2D(textureId, 1, (channels == 4) ? GL_RGBA8 : GL_RGB8, width, height);

        // 传入图像数据并生成mipmap（后期资源管理可将Texture和Upload分开，从而实现内存最大化利用）
        glTextureSubImage2D(textureId, 0, 0, 0, width, height, (channels == 4) ? GL_RGBA : GL_RGB, GL_UNSIGNED_BYTE, data);
        glGenerateTextureMipmap(textureId);

        // 释放图像数据
        stbi_image_free(data);

        auto texture = Texture{textureId, GL_TEXTURE_2D, TexelFormat::RGBA, Dimension2D{(std::size_t)width, (std::size_t)height}, 1, 1, 1};
        m_textureCache[srcPath] = texture;
        LOG_DEBUG_CORE("Texture from {0} created with size {1}x{2}", srcPath, width, height);

        return std::move(texture);
    }

    // 创建天空盒纹理
    Texture createTextureCubemap(const std::vector<std::string> &srcPaths)
    {
        GLuint textureId;
        glCreateTextures(GL_TEXTURE_CUBE_MAP, 1, &textureId);

        int width, height, channels;
        for (size_t i = 0; i < srcPaths.size(); i++)
        {
            unsigned char *data = stbi_load(srcPaths[i].c_str(), &width, &height, &channels, 0);
            if (!data)
            {
                LOG_ERROR_CORE("Failed to load texture: {0}", srcPaths[i]);
                return {};
            }

            glTextureStorage2D(textureId, 1, (channels == 4) ? GL_RGBA8 : GL_RGB8, width, height);
            glTextureSubImage3D(textureId, 0, 0, 0, i, width, height, 1, (channels == 4) ? GL_RGBA : GL_RGB, GL_UNSIGNED_BYTE, data);

            stbi_image_free(data);
        }

        // TODO：天空盒暂不缓存，等决定了其它Texture的hash方式
        return Texture{textureId, GL_TEXTURE_CUBE_MAP, TexelFormat::RGBA, Dimension2D{(std::size_t)width, (std::size_t)height}, 1, 1, 6};
    }

    // 创建单个着色器
    GLuint RenderResource::createShader(GLenum type, const std::string &srcPath)
    {
        std::string shaderCodeStr;
        std::ifstream shaderFile;
        shaderFile.exceptions(std::ifstream::failbit | std::ifstream::badbit);

        try
        {
            shaderFile.open(srcPath);
            std::stringstream shaderStream;
            shaderStream << shaderFile.rdbuf();
            shaderFile.close();

            shaderCodeStr = shaderStream.str();
        }
        catch (std::ifstream::failure e)
        {
            LOG_ERROR_CORE("Failed to read shader file: {0}", srcPath);
        }

        const GLchar *shaderCode = shaderCodeStr.c_str();
        GLuint shader = glCreateShader(type);
        glShaderSource(shader, 1, &shaderCode, nullptr);
        glCompileShader(shader);

        GLint success;
        glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
        if (!success)
        {
            GLchar infoLog[512];
            glGetShaderInfoLog(shader, 512, nullptr, infoLog);
            LOG_ERROR_CORE("Shader from {0} compile error! msg: \n{1}", srcPath, infoLog);
        }
        else
        {
            LOG_INFO_CORE("Shader of {0}, compile success!", srcPath);
        }

        return shader;
    }
    // 创建着色器程序
    GLuint RenderResource::createShaderProgram(std::initializer_list<GLuint> shaders)
    {
        const auto program = glCreateProgram();
        if (program == GL_NONE)
        {
            RM_ASSERT(false, "Failed to create shader program");
        }

        for (auto shader : shaders)
            if (shader != GL_NONE)
                glAttachShader(program, shader);

        glLinkProgram(program);

        GLint status;
        glGetProgramiv(program, GL_LINK_STATUS, &status);
        if (GL_FALSE == status)
        {
            std::string errorMsg = "Program linking error!";
            GLint infoLogLength;
            glGetProgramiv(program, GL_INFO_LOG_LENGTH, &infoLogLength);
            if (infoLogLength > 0)
            {
                std::string infoLog("", infoLogLength);
                glGetProgramInfoLog(program, infoLogLength, nullptr, infoLog.data());
                errorMsg += infoLog;
            }
            RM_ASSERT(false, errorMsg);
        }
        for (auto shader : shaders)
        {
            if (shader != GL_NONE)
            {
                // 链接后释放着色器资源
                glDeleteShader(shader);
            }
        }

        return program;
    }
    GLuint RenderResource::createShaderProgram(const std::string &vertPath,
                                               const std::string &fragPath,
                                               const std::string &geomPath = "")
    {
        GLuint vertShader = createShader(GL_VERTEX_SHADER, vertPath);
        GLuint fragShader = createShader(GL_FRAGMENT_SHADER, fragPath);
        GLuint geomShader = GL_NONE;
        if (!geomPath.empty())
        {
            geomShader = createShader(GL_GEOMETRY_SHADER, geomPath);
        }

        return createShaderProgram({vertShader, fragShader, geomShader});
    }
} // namespace RMEngine
