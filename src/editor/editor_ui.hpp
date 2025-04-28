#pragma once

#include "panel/editor_panel_base.hpp"
#include "core/base/ptr_macro.hpp"

#include<unordered_map>
#include <vector>

namespace RMEngine
{
    enum class PanelType
    {
        Scene,
        Inspector,
        Console,
        Hierarchy,
        Resources
    };

    class EditorUI
    {
    public:
        EditorUI() = default;
        ~EditorUI() = default;

        void init();
        void initPanels();
        void pretick(float deltaTime);
        void tick(float deltaTime);
        void present();
        void clear();

    private:
        void drawTopMenuBar();
        void drawDockSpace();
        void drawPanels(float deltaTime);
        void drawScenePanel(float deltaTime);

        void ImGuiTest();

        // TODO: 逐步补全
        std::vector<PanelType> m_panelOrder = {
            PanelType::Scene,
            PanelType::Console,
            PanelType::Hierarchy,
            PanelType::Inspector,
            PanelType::Resources

        };
        std::unordered_map<PanelType, UPtr<PanelBase>> m_panels;
    };
} // namespace RMEngine
