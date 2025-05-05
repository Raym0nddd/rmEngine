#pragma once
#include "editor_panel_base.hpp"
#include "function/render/opengl_texture.hpp"

#include <string>
#include <cstdint>
#include <ImGuizmo.h>

namespace RMEngine
{
    class ScenePanel : public PanelBase
    {
    public:
        ScenePanel() = default;
        ~ScenePanel() = default;

        void init() override;
        void tick(float deltaTime) override;
        void clear() override;

    private:
        void handleKeyboardInput();

        // ImGuizmo相关
        ImGuizmo::OPERATION m_GuizmoOperation = ImGuizmo::OPERATION::TRANSLATE;
        ImGuizmo::MODE m_GuizmoMode = ImGuizmo::MODE::LOCAL;

        uint32_t m_frameTexture = 0;
        bool m_isFocusMode = false;

        // PlayMode Bar相关图标
        bool m_isPlayMode = false;
        const float m_iconSize = 40.f;

        std::string m_pauseIconPath;
        std::string m_playIconPath;
        Texture m_pauseIconTexture;
        Texture m_playIconTexture;
    };
} // namespace RMEngine
