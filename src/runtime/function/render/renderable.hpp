#pragma once

#include "opengl_mesh.hpp"
#include "render_material.hpp"

#include <optional>
#include <glm/gtc/matrix_transform.hpp>

namespace RMEngine
{
    enum class RenderableType
    {
        // 目前只有默认和UI
        Default,
        UI,
    };

    struct RenderableUIData
    {
        enum class UIType
        {
            Image,
            Button,
            Text,
        };

        UIType type;
        // 匿名联合体&结构体：节省内存
        union
        {
            struct 
            {
                int a;
            } ImageData;
            struct 
            {
                char b;
            } ButtonData;
            struct
            {
                float c;
            } TextData;
        };
    };

    struct Transform
    {
        glm::vec3 position {0.0f};
        glm::vec3 rotationEular {0.0f};
        glm::vec3 scale {1.0f};

        glm::mat4 getModelMatrix() const
        {
            glm::mat4 model = glm::mat4(1.0f);
            model = glm::translate(model, position);
            model = glm::rotate(model, glm::radians(rotationEular.x), glm::vec3(1.0f, 0.0f, 0.0f));
            model = glm::rotate(model, glm::radians(rotationEular.y), glm::vec3(0.0f, 1.0f, 0.0f));
            model = glm::rotate(model, glm::radians(rotationEular.z), glm::vec3(0.0f, 0.0f, 1.0f));
            model = glm::scale(model, scale);
            return model;
        }
    };

    // 可被渲染的数据对象（包括UI） 
    struct Renderable
    {
        RenderableType type;

        Transform transform;
        const Mesh& mesh;
        Ptr<Material> material = nullptr;

        std::optional<RenderableUIData> uiData;
        
        // TODO：视锥剔除的AABB
    };

    struct RenderableGroup
    {
        bool isInstancing = false;
        std::vector<Renderable> renderables;
    };

} // namespace RMEngine
