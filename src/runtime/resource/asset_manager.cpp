#include "asset_manager.hpp"
#include "core/base/macro.hpp"

#include <filesystem>

namespace RMEngine
{
    void AssetManager::init() {}
    void AssetManager::clear() {}

    std::string AssetManager::getAssetRootPath() const
    {
        return ASSET_PATH;
    }

    std::string AssetManager::getAssetRootPath(AssetType type) const
    {
        switch (type)
        {
        case AssetType::Texture2D:
            return TEXTURE_PATH;
        case AssetType::TextureCubemap:
            return CUBEMAP_PATH;
        case AssetType::ShaderProgram:
            return SHADER_PATH;
        case AssetType::Mesh:
            return MODEL_PATH;
        case AssetType::Font:
            return FONT_PATH;
        case AssetType::Icon:
            return ICON_PATH;
        case AssetType::Scene:
            return SCENE_PATH;
        case AssetType::Script:
            return SCRIPT_PATH;
        default:
            LOG_ERROR_CORE("Unknown Asset Type!");
            return ASSET_PATH;
        }
    }

    std::string AssetManager::getAssetPath(AssetType type, std::string fileName) const
    {
        std::string path;
        switch (type)
        {
        case AssetType::Texture2D:
            path = TEXTURE_PATH;
            break;
        case AssetType::TextureCubemap:
            path = CUBEMAP_PATH;
            break;
        case AssetType::ShaderProgram:
            path = SHADER_PATH;
            break;
        case AssetType::Mesh:
            path = MODEL_PATH;
            break;
        case AssetType::Font:
            path = FONT_PATH;
            break;
        case AssetType::Icon:
            path = ICON_PATH;
            break;
        case AssetType::Scene:
            path = SCENE_PATH;
            break;
        case AssetType::Script:
            path = SCRIPT_PATH;
            break;
        default:
            LOG_ERROR_CORE("Unknown Asset Type!");
            path = ASSET_PATH;
            break;
        }

        path += fileName;
        if (!std::filesystem::exists(path))
        {
            LOG_ERROR_CORE("Asset file not found: {0}", path);
            return "";
        }

        return path;
    }

} // namespace RMEngine
