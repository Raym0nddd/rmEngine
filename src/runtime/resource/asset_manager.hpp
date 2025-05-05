#pragma once
#include "core/base/singleton_wrapper.hpp"

#include <string>

namespace RMEngine
{
    enum class AssetType
    {
        Texture2D = 0,
        TextureCubemap,
        ShaderProgram,
        Mesh,
        Font,
        Icon,
        Script,
        // Material,
        Scene,
        Count // 用来统计枚举量的个数，不可删除
    };

    class AssetManager : public Singleton<AssetManager>
    {
    public:
        AssetManager() = default;
        ~AssetManager() = default;

        void init();
        void clear();
        std::string getAssetPath(AssetType type, std::string fileName) const;
        std::string getAssetRootPath() const;
        std::string getAssetRootPath(AssetType type) const;

    private:
        // TODO：后续这里的AssetPath改为读取config
        static inline const std::string ASSET_PATH = "C:\\Users\\90457\\Favorites\\Learning\\CG\\GAMES104\\rmEngine\\rmEngine\\asset";
        static inline const std::string SHADER_PATH = ASSET_PATH + "/shader/";
        static inline const std::string TEXTURE_PATH = ASSET_PATH + "/texture/";
        static inline const std::string MODEL_PATH = ASSET_PATH + "/model/";
        static inline const std::string FONT_PATH = ASSET_PATH + "/font/";
        static inline const std::string CUBEMAP_PATH = ASSET_PATH + "/cubemap/";
        static inline const std::string ICON_PATH = ASSET_PATH + "/icon/";
        static inline const std::string SCENE_PATH = ASSET_PATH + "/scene/";
        static inline const std::string SCRIPT_PATH = ASSET_PATH + "/script/";
        // static inline const std::string MATERIAL_PATH = ASSET_PATH + "/material/";
        // static inline const std::string AUDIO_PATH = ASSET_PATH + "/audio/";
    };
} // namespace RMEngine
