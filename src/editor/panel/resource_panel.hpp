#pragma once
#include "editor_panel_base.hpp"
#include "function/render/opengl_texture.hpp"

#include <filesystem>
#include <vector>

namespace RMEngine
{
    class Texture;
    class ResourcePanel : public PanelBase
    {
        // 存储资源渲染数据的结构体，或许已经不需要了？
        struct ResourceItem
        {
            std::filesystem::path path; // 资源路径
            std::string name;           // 资源名称
            std::string type;           // 资源类型（后续扩展可以使用enum）
            bool isSelected = false;    // 是否被选中
        };

    public:
        ResourcePanel() = default;
        ~ResourcePanel() override = default;

        void init() override;
        void tick(float deltaTime) override;
        void clear() override;

        // 辅助函数：截断文本并添加省略号
        std::string truncateTextWithEllipsis(const std::string &text, float maxWidth);

    private:
        // 初始化的时候通过assetMgr读取的资源路径
        std::string m_file_icon_path;
        std::string m_dir_icon_path;
        Texture m_dir_icon_texture;
        Texture m_file_icon_texture;

        uint32_t m_current_selected_item_idx = -1; // 当前选中的资源索引
        std::filesystem::path m_root_folder_path;
        std::filesystem::path m_current_folder_path;
        std::vector<ResourceItem> m_resource_items; // 存储资源渲染数据的容器

        int m_current_icon_size = 64; // 图标大小，同时也是列的宽度
        int m_current_padding = 8;    // 图标间距
        int m_current_col_num;

        void drawTopBar(const float, const float);
        void drawResourceItem(const float, const float);
        void drawBottomBar(const float, const float);
        void updateTableLayout(const float);
        void EnterDirectory(std::filesystem::path path); // 刷新资源列表
    };
} // namespace RMEngine
