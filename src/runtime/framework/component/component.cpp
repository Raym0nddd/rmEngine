#include "component.hpp"
#include "resource/res_loader/assimp_model_loader.hpp"
#include "resource/geometry_factory.hpp"

namespace RMEngine
{
    MeshFilterComponent::MeshFilterComponent(bool fromFile, std::string meshRes, std::vector<Mesh> meshes)
        : fromFile(fromFile), meshRes(meshRes), meshes(std::move(meshes))
    {
        // 如果是从文件中加载模型，则加载模型
        if (this->meshes.empty() && !meshRes.empty())
        {
            loadMesh();
        }
    }

    MeshFilterComponent::~MeshFilterComponent()
    {
        // 释放资源
        for (auto &mesh : meshes)
        {
            RenderResource::getInstance().destroyMesh(mesh);
        }
    }
    void MeshFilterComponent::loadMesh()
    {
        if(meshRes.empty())
        {
            LOG_ERROR_CORE("Mesh resource is empty!");
            return;
        }

        if (fromFile)
        {
            // 从文件中加载模型
            this->meshes = AssimpModelLoader::loadModelMesh(meshRes);
        }
        else
        {
            // 从几何工厂中加载模型
            if(meshRes == "Triangle")
            {
                this->meshes.push_back(GeometryFactory::createTriangle());
            }
            else if(meshRes == "Quad")
            {
                this->meshes.push_back(GeometryFactory::createQuad());
            }
            else
            {
                LOG_ERROR_CORE("Mesh resource {0} not found!", meshRes);
            }
        }
    }
} // namespace RMEngine
