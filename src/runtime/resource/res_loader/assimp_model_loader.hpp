#pragma once

#include "function/render/opengl_mesh.hpp"
#include "core/base/marco.hpp"

#include <assimp/Importer.hpp>      // 导入器
#include <assimp/scene.h>           // 场景
#include <assimp/postprocess.h>     // 后处理

namespace RMEngine
{
    class AssimpModelLoader
    {
    public:
        // 从文件中加载模型
        std::vector<Mesh> static loadModel(const std::string &path)
        {
            Assimp::Importer importer;
            // 从文件中读取模型
            const aiScene *scene = importer.ReadFile(path, aiProcess_Triangulate | aiProcess_FlipUVs | aiProcess_GenNormals | aiProcess_CalcTangentSpace);
            
            // 检查读取结果
            if (!scene || scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE || !scene->mRootNode)
            {
                LOG_ERROR_CORE("Failed to load the .obj model: {0}, error message: {1}", path, importer.GetErrorString());
                return std::move(std::vector<Mesh>());
            }

            return processNode(scene, scene->mRootNode);
        }

    private:
        // 递归处理节点
        static std::vector<Mesh> processNode(const aiScene *scene, const aiNode *node)
        {
            std::vector<Mesh> meshes;
            for (uint32_t i = 0; i < node->mNumMeshes; i++)
            {
                aiMesh *aimesh = scene->mMeshes[node->mMeshes[i]];
                meshes.emplace_back(processMesh(scene, aimesh));
            }

            for (uint32_t i = 0; i < node->mNumChildren; i++)
            {
                auto childMeshes = processNode(scene, node->mChildren[i]);
                meshes.insert(meshes.end(), childMeshes.begin(), childMeshes.end());
            }

            return std::move(meshes);
        }

        // 处理网格数据
        static Mesh processMesh(const aiScene *scene, const aiMesh *aimesh)
        {
            Mesh mesh {};
            mesh.name = aimesh->mName.C_Str();
            
            // 顶点数据
            for (uint32_t i = 0; i < aimesh->mNumVertices; i++)
            {
                Vertex vertex;
                vertex.position = glm::vec3(aimesh->mVertices[i].x, aimesh->mVertices[i].y, aimesh->mVertices[i].z);
                
                // 法线数据
                if(aimesh->HasNormals())
                    vertex.normal = glm::vec3(aimesh->mNormals[i].x, aimesh->mNormals[i].y, aimesh->mNormals[i].z);
                else
                    vertex.normal = glm::vec3(0.0f, 0.0f, 0.0f); 
                
                // 纹理坐标
                if (aimesh->mTextureCoords[0])
                {
                    vertex.uv = glm::vec2(aimesh->mTextureCoords[0][i].x, aimesh->mTextureCoords[0][i].y);
                    // 切线和副切线
                    vertex.tangent = glm::vec3(aimesh->mTangents[i].x, aimesh->mTangents[i].y, aimesh->mTangents[i].z);
                    vertex.bitangent = glm::vec3(aimesh->mBitangents[i].x, aimesh->mBitangents[i].y, aimesh->mBitangents[i].z);
                }
                else
                {
                    vertex.uv = glm::vec2(0.0f, 0.0f);
                }

                mesh.vertices.emplace_back(vertex);
            }

            // 索引数据
            for (uint32_t i = 0; i < aimesh->mNumFaces; i++)
            {
                aiFace face = aimesh->mFaces[i];
                for (uint32_t j = 0; j < face.mNumIndices; j++)
                {
                    mesh.indices.push_back(face.mIndices[j]);
                }
            }
            
            // 返回右值
            return std::move(mesh);
        }
    };
} // namespace RMEngine

