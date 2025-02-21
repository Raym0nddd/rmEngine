#pragma once

#include "opengl_manager.hpp"

namespace RMEngine
{

    // 物体挂载的材质
    class Material
    {
    public:
        friend class OpenglManager;

        Material() = delete;
        Material(const std::string& texturePath);
        ~Material() = default;

        std::string getTexture() const;
        void setTextrue();

        // 用于资源管理的 Hash
        std::size_t getHash() const;

    private:
        // 目前只有 颜色贴图 一个property，且没有Shader（默认全局物体使用 Phone/PBR）
        std::string m_texture_path;

    };
} // namespace RMEngine
