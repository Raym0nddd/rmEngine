#include "resource_panel.hpp"
#include "resource/asset_manager.hpp"
#include "core/base/macro.hpp"
#include "function/render/render_resource.hpp"

#include <imgui.h>

namespace RMEngine
{
    void ResourcePanel::init()
    {
        // 根据AssetMgr初始化图标路径
        m_dir_icon_path = AssetManager::getInstance().getAssetPath(AssetType::Icon, "folder2.png");
        m_file_icon_path = AssetManager::getInstance().getAssetPath(AssetType::Icon, "file2.png");
        m_dir_icon_texture = RenderResource::getInstance().createTexture2D(m_dir_icon_path);
        m_file_icon_texture = RenderResource::getInstance().createTexture2D(m_file_icon_path);

        // FIXME：后续改为读取当前project的路径，初始化Item
        m_root_folder_path = AssetManager::getInstance().getAssetRootPath();
        EnterDirectory(m_root_folder_path);
    }

    void ResourcePanel::clear() {}

    void ResourcePanel::tick(float deltaTime)
    {

        ImGui::Begin("Resource", nullptr, ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse);
        float availWidth = ImGui::GetContentRegionAvail().x;
        float availHeight = ImGui::GetContentRegionAvail().y;
        if (availWidth > 0.0f)
        {
            const float topBarHeight = 50.0f;
            const float bottomBarHeight = 50.0f;
            float tableHeight = availHeight - topBarHeight - bottomBarHeight;

            // 刷新布局参数
            updateTableLayout(availWidth);
            // 绘制资源项
            drawTopBar(availWidth, topBarHeight);
            // 绘制资源项表格
            drawResourceItem(availWidth, tableHeight);
            // 绘制底部栏
            drawBottomBar(availWidth, bottomBarHeight);
        }

        ImGui::End();
    }

    void ResourcePanel::drawTopBar(const float availWidth, const float barHeight)
    {
        if (ImGui::BeginChild("TopBar", ImVec2(0, barHeight), true))
        {
            // 左侧: 返回按钮
            if (ImGui::Button("Return"))
            {
                if (m_current_folder_path != m_root_folder_path && m_current_folder_path.has_parent_path())
                {
                    EnterDirectory(m_current_folder_path.parent_path());
                }
            }
            ImGui::SameLine();
            ImGui::Text("Current Directory: %s", m_current_folder_path.filename().string().c_str());

            ImGui::SameLine();
            // 滑动条: 图标大小和间距
            float rightSectionWidth = availWidth / 3.0f;
            float sliderWidth = rightSectionWidth / 3.0f;
            ImGui::SetCursorPosX(availWidth - rightSectionWidth);
            ImGui::PushItemWidth(sliderWidth);
            ImGui::SliderInt("Icon Size", &m_current_icon_size, 16, 128);
            ImGui::PopItemWidth();
            ImGui::SameLine();
            ImGui::PushItemWidth(sliderWidth);
            ImGui::SliderInt("Padding", &m_current_padding, 0, 20);
            ImGui::PopItemWidth();
        }
        ImGui::EndChild();
    }

    void ResourcePanel::drawResourceItem(const float availWidth, const float tableHeight)
    {
        ImGui::BeginChild("ResourceItems", ImVec2(0, tableHeight), true);
        // 使用固定宽度且不允许调整大小，不显示分割线
        if (!ImGui::BeginTable("ResourceItemsTable",
                               static_cast<int>(m_current_col_num),
                               ImGuiTableFlags_SizingFixedFit | ImGuiTableFlags_ScrollY))
        {
            ImGui::EndChild();
            return;
        }

        // 针对每一列设置固定宽度，不可调整大小
        for (int col = 0; col < static_cast<int>(m_current_col_num); col++)
        {
            float cellWidth = m_current_icon_size + 2 * m_current_padding; // 图标宽度+间距
            ImGui::TableSetupColumn(nullptr, ImGuiTableColumnFlags_NoResize, cellWidth);
        }

        int itemIndex = 0;
        for (auto &item : m_resource_items)
        {
            if (itemIndex % static_cast<int>(m_current_col_num) == 0)
                ImGui::TableNextRow();
            ImGui::TableSetColumnIndex(itemIndex % static_cast<int>(m_current_col_num));

            ImGui::BeginGroup();
            // 增加额外 padding
            ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(m_current_padding, m_current_padding));
            ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(m_current_padding, m_current_padding));

            if (item.isSelected)
            {
                ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.2f, 0.4f, 0.8f, 0.5f));        // 选中时背景高亮
                ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.3f, 0.5f, 0.9f, 0.5f)); // 选中并悬停
                ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImVec4(0.4f, 0.6f, 1.0f, 0.5f));  // 选中并点击
                ImGui::PushStyleVar(ImGuiStyleVar_FrameBorderSize, 2.0f);                      // 选中时显示边框
                ImGui::PushStyleColor(ImGuiCol_Border, ImVec4(0.5f, 0.8f, 1.0f, 0.7f));        // 边框颜色
            }
            else
            {
                ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0, 0, 0, 0));           // 按钮背景透明
                ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(1, 1, 1, 0.1f)); // 悬停时轻微高亮
                ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImVec4(1, 1, 1, 0.2f));  // 点击时轻微高亮
                ImGui::PushStyleVar(ImGuiStyleVar_FrameBorderSize, 0.0f);             // 移除边框
                ImGui::PushStyleColor(ImGuiCol_Border, ImVec4(0, 0, 0, 0));           // 透明边框
            }

            // 根据文件类型选择图标
            ImTextureID iconTexture = (item.type == "Directory") ? static_cast<ImTextureID>(m_dir_icon_texture.getId())
                                                                 : static_cast<ImTextureID>(m_file_icon_texture.getId());

            if (ImGui::ImageButton(item.name.c_str(), iconTexture, ImVec2(m_current_icon_size, m_current_icon_size)))
            {
                if (item.type == "Directory")
                    EnterDirectory(item.path);
                else if (m_current_selected_item_idx != itemIndex)
                {
                    if (m_current_selected_item_idx != -1 && m_current_selected_item_idx < m_resource_items.size())
                    {
                        auto &previousItem = m_resource_items[m_current_selected_item_idx];
                        previousItem.isSelected = false; // 取消上一个选中项的选中状态
                    }
                    m_current_selected_item_idx = itemIndex;
                    item.isSelected = true;
                    // TODO：处理文件的拖动事件
                }
            }

            ImGui::PopStyleVar(3);
            ImGui::PopStyleColor(4);

            // 为文本设置居中显示并限制宽度，过长使用省略号截断，防止Table列宽度不一致
            float iconWidth = m_current_icon_size;
            std::string displayText = truncateTextWithEllipsis(item.name, iconWidth);

            // 居中文本 - 计算左侧偏移量
            float truncatedTextWidth = ImGui::CalcTextSize(displayText.c_str()).x;
            float centeredPosX = ImGui::GetCursorPosX() + (iconWidth - truncatedTextWidth) * 0.5f;
            ImGui::SetCursorPosX(centeredPosX);
            ImGui::Text("%s", displayText.c_str());

            ImGui::EndGroup();
            itemIndex++;
        }
        ImGui::EndTable();
        ImGui::EndChild();
    }

    void ResourcePanel::drawBottomBar(const float availWidth, const float barHeight)
    {
        // 没有选中项时不绘制底部栏
        if (m_current_selected_item_idx == -1 || m_current_selected_item_idx >= m_resource_items.size())
            return;

        auto selectedItem = m_resource_items[m_current_selected_item_idx];
        ImGui::Separator();
        ImGui::BeginChild("BottomBar", ImVec2(0, barHeight), true);
        ImGui::Text("Selected: %s", selectedItem.name.c_str());
        ImGui::EndChild();
    }

    void ResourcePanel::updateTableLayout(const float avalWidth)
    {
        // 计算当前列数
        float cellWidth = m_current_icon_size + 2 * m_current_padding; // 图标宽度+间距
        m_current_col_num = std::max(1.0f, std::floor(avalWidth / cellWidth));

        // LOG_DEBUG_CORE("ResourcePanel: avalWidth {0}, colNum {1}, iconSize {2}",
        //    avalWidth, m_current_col_num, m_current_icon_size);
    }

    void ResourcePanel::EnterDirectory(std::filesystem::path path)
    {
        // 判断合法性
        if (!std::filesystem::exists(path))
        {
            LOG_ERROR_CORE("Directory does not exist: {0}", path.string());
            return;
        }
        if (!std::filesystem::is_directory(path))
        {
            LOG_ERROR_CORE("Path is not a directory: {0}", path.string());
            return;
        }

        // 更新当前目录路径
        m_current_folder_path = path;
        m_current_selected_item_idx = -1;
        m_resource_items.clear();

        // 遍历目录下的所有文件和子目录
        for (const auto &entry : std::filesystem::directory_iterator(path))
        {
            ResourceItem item;
            item.path = entry.path();
            item.name = entry.path().filename().string();
            item.type = entry.is_directory() ? "Directory" : "File";
            m_resource_items.push_back(item);
        }
    }

    std::string ResourcePanel::truncateTextWithEllipsis(const std::string &text, float maxWidth)
    {
        const char *ellipsis = "...";

        float textWidth = ImGui::CalcTextSize(text.c_str()).x;
        if (textWidth <= maxWidth)
            return text;

        // 计算省略号的宽度
        float ellipsisWidth = ImGui::CalcTextSize(ellipsis).x;

        // 可用于显示文本的宽度(减去省略号宽度)
        float availableWidth = maxWidth - ellipsisWidth;

        // 如果可用宽度太小，只显示省略号
        if (availableWidth <= 0)
            return ellipsis;

        // 从文本开头开始，逐渐增加长度，找到合适的截断位置
        size_t len = 1;
        while (len < text.length())
        {
            std::string temp = text.substr(0, len);
            if (ImGui::CalcTextSize(temp.c_str()).x > availableWidth)
                break;
            len++;
        }

        // 返回截断后的文本加省略号
        return text.substr(0, len - 1) + ellipsis;
    }

} // namespace RMEngine
