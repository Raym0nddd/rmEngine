#pragma once

#include "function/render/opengl_mesh.hpp"
#include "function/render/render_material.hpp"
#include "function/render/blinn_phong_material.hpp"
#include "core/base/macro.hpp"
#include "resource/asset_manager.hpp"
#include "function/render/render_resource.hpp"

#include <assimp/Importer.hpp>  // 导入器
#include <assimp/scene.h>       // 场景
#include <assimp/postprocess.h> // 后处理

#include <vector>
#include <tuple>

namespace RMEngine
{
    class AssimpModelLoader
    {
    public:
        // 从文件中加载模型
        std::tuple<std::vector<Mesh>, std::vector<Ptr<Material>>> static loadModel(const std::string &objPath)
        {
            auto modelPath = AssetManager::getInstance().getAssetPath(AssetType::Mesh, objPath);

            LOG_DEBUG_CORE("Loading model from {0} ...", modelPath);
            // 加载vao、ebo等
            auto [meshes, materials] = AssimpModelLoader::loadModelInternal(modelPath);
            for (auto &mesh : meshes)
            {
                RenderResource::getInstance().createMesh(mesh);
            }

            return std::make_tuple(std::move(meshes), std::move(materials));
        }

        std::vector<Mesh> static loadModelMesh(const std::string &objPath)
        {
            Assimp::Importer importer;
            auto modelPath = AssetManager::getInstance().getAssetPath(AssetType::Mesh, objPath);
            const aiScene *scene = importer.ReadFile(modelPath, aiProcess_Triangulate | aiProcess_FlipUVs | aiProcess_GenNormals | aiProcess_CalcTangentSpace);
            if (!scene || scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE || !scene->mRootNode)
            {
                LOG_ERROR_CORE("Failed to load the .obj model: {0}, error message: {1}", objPath, importer.GetErrorString());
                return std::vector<Mesh>();
            }

            std::vector<Mesh> meshes = processNode(scene, scene->mRootNode);
            for (auto &mesh : meshes)
            {
                RenderResource::getInstance().createMesh(mesh);
            }

            return std::move(meshes);
        }

        std::tuple<std::vector<Mesh>, std::vector<Ptr<Material>>> static loadModelInternal(const std::string &path)
        {
            Assimp::Importer importer;
            // 从文件中读取模型
            const aiScene *scene = importer.ReadFile(path, aiProcess_Triangulate | aiProcess_FlipUVs | aiProcess_GenNormals | aiProcess_CalcTangentSpace);

            // 检查读取结果
            if (!scene || scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE || !scene->mRootNode)
            {
                LOG_ERROR_CORE("Failed to load the .obj model: {0}, error message: {1}", path, importer.GetErrorString());
                return std::make_tuple(std::vector<Mesh>(), std::vector<Ptr<Material>>());
            }

            return std::make_tuple(processNode(scene, scene->mRootNode), processMaterial(scene));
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
            Mesh mesh{};
            mesh.name = aimesh->mName.C_Str();

            // 顶点数据
            for (uint32_t i = 0; i < aimesh->mNumVertices; i++)
            {
                Vertex vertex;
                vertex.position = glm::vec3(aimesh->mVertices[i].x, aimesh->mVertices[i].y, aimesh->mVertices[i].z);

                // 法线数据
                if (aimesh->HasNormals())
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

            // 材质索引
            mesh.matIndex = aimesh->mMaterialIndex;

            // 返回右值
            return std::move(mesh);
        }

        static std::vector<Ptr<Material>> processMaterial(const aiScene *scene)
        {
            std::vector<Ptr<Material>> materials;

            for (uint32_t i = 0; i < scene->mNumMaterials; i++)
            {
                aiMaterial *material = scene->mMaterials[i];
                // 默认使用Blinn-Phong材质
                Ptr<BlinnPhongMaterial> mat = std::make_shared<BlinnPhongMaterial>();

                // 漫反射贴图
                for (uint32_t j = 0; j < material->GetTextureCount(aiTextureType_DIFFUSE); j++)
                {
                    aiString str;
                    material->GetTexture(aiTextureType_DIFFUSE, j, &str);
                    mat->setDiffuseTexture(str.C_Str());
                }

                // 高光贴图
                for (uint32_t j = 0; j < material->GetTextureCount(aiTextureType_SPECULAR); j++)
                {
                    aiString str;
                    material->GetTexture(aiTextureType_SPECULAR, j, &str);
                    mat->setSpecularTexture(str.C_Str());
                }

                // 法线贴图
                for (uint32_t j = 0; j < material->GetTextureCount(aiTextureType_NORMALS); j++)
                {
                    aiString str;
                    material->GetTexture(aiTextureType_NORMALS, j, &str);
                    mat->setNormalTexture(str.C_Str());
                }

                // 高度贴图
                for (uint32_t j = 0; j < material->GetTextureCount(aiTextureType_HEIGHT); j++)
                {
                    aiString str;
                    material->GetTexture(aiTextureType_HEIGHT, j, &str);
                    mat->setHeightTexture(str.C_Str());
                }

                // 保证mat的顺序与mesh的材质索引一致
                materials.emplace_back(mat);
            }

            return std::move(materials);
        }
    };
} // namespace RMEngine
