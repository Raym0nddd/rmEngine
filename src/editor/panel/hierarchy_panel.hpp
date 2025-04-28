#pragma once
#include "editor_panel_base.hpp"
#include "core/base/ptr_macro.hpp"

#include <imgui.h>

namespace RMEngine
{
    class GameObject;
    class LogicScene;

    class HierarchyPanel : public PanelBase
    {
    public:
        HierarchyPanel() = default;
        ~HierarchyPanel() = default;

        void init() override;
        void tick(float deltaTime) override;
        void clear() override;

    private:
        void DrawEntityNode(Ptr<GameObject> object);
        
        ImGuiTextFilter m_filter;
        Ptr<LogicScene> m_currentScene = nullptr;
    };
} // namespace RMEngine