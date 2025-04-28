#include "hierarchy_panel.hpp"
#include "framework/scene/scene_manager.hpp"
#include "framework/object/object.hpp"

#include "imgui.h"

namespace RMEngine
{
    void HierarchyPanel::init()
    {
        auto &sceneManager = SceneManager::getInstance();
        m_currentScene = sceneManager.getCurrentScene();
        // TODO：切场景时需要重新获取
    }

    void HierarchyPanel::tick(float deltaTime)
    {
        if (ImGui::Begin("Hierarchy"))
        {
            // 筛选栏
            ImGui::SetNextItemWidth(-FLT_MIN);
            ImGui::SetNextItemShortcut(ImGuiMod_Ctrl | ImGuiKey_F, ImGuiInputFlags_Tooltip);
            ImGui::PushItemFlag(ImGuiItemFlags_NoNavDefaultFocus, true);
            if (ImGui::InputTextWithHint("##Filter", "incl,-excl", m_filter.InputBuf, IM_ARRAYSIZE(m_filter.InputBuf), ImGuiInputTextFlags_EscapeClearsAll))
                m_filter.Build();
            ImGui::PopItemFlag();

            // 场景图树
            if (ImGui::BeginTable("HierarchyTable", 1, ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg))
            {
                auto rootObject = m_currentScene->getRootObject();
                auto rootChildren = rootObject->getChildren();
                ImGui::TableSetupColumn(rootObject->getName().c_str(), ImGuiTableColumnFlags_WidthStretch);
                ImGui::TableHeadersRow();

                // 递归地绘制场景图
                for (auto child : rootChildren)
                {
                    if (m_filter.PassFilter(child->getName().c_str()))
                        DrawEntityNode(child);
                }

                ImGui::EndTable();
            }
        }

        ImGui::End();
    }

    void HierarchyPanel::clear() {}

    // 目前基于ImGui的Table进行实现
    void HierarchyPanel::DrawEntityNode(Ptr<GameObject> object)
    {
        ImGui::TableNextRow();
        ImGui::TableNextColumn();
        ImGui::PushID(object->getId());

        auto name = object->getName();
        auto children = object->getChildren();
        ImGuiTreeNodeFlags flags =
            ImGuiTreeNodeFlags_OpenOnArrow |
            ImGuiTreeNodeFlags_NavLeftJumpsBackHere |
            ImGuiTreeNodeFlags_OpenOnDoubleClick |
            ImGuiTreeNodeFlags_SpanFullWidth;
        if (object->isSelected())
            flags |= ImGuiTreeNodeFlags_Selected;
        if (children.size() == 0)
            flags |= ImGuiTreeNodeFlags_Leaf;

        // 禁用对象设置灰色文本
        bool isEnabled = object->isEnabled(); // 假设有此方法，若无需先添加
        if (!isEnabled)
        {
            ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.5f, 0.5f, 0.5f, 1.0f));
        }
        bool node_opened = ImGui::TreeNodeEx("", flags, "%s", name.c_str());
        if (ImGui::IsItemClicked())
        {
            m_currentScene->setSelectedObject(object);
        }
        if (!isEnabled)
        {
            // 恢复文本颜色
            ImGui::PopStyleColor();
        }

        if (node_opened)
        {
            for (auto child : object->getChildren())
            {
                DrawEntityNode(child);
            }
            ImGui::TreePop();
        }

        ImGui::PopID();
    }
} // namespace RMEngine
