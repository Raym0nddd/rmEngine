#pragma once

#include "opengl_manager.hpp"
#include "opengl_mesh.hpp"
#include "render_material.hpp"

#include <optional>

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

    // 可被渲染的数据对象（包括UI） 
    struct Renderable
    {
        RenderableType type;

        std::weak_ptr<Mesh> mesh = nullptr;
        std::weak_ptr<Material> mat = nullptr;

        // TODO：视锥剔除的AABB
        std::optional<RenderableUIData> uiData;
    };

    struct RenderableGroup
    {
        bool isInstancing {false};
        std::vector<Renderable> renderables;
    }

} // namespace RMEngine
