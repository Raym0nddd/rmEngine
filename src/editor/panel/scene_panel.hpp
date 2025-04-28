#pragma once
#include "editor_panel_base.hpp"

#include <cstdint>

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

        uint32_t m_frameTexture = 0;
        bool m_isFocusMode = false;
    };
} // namespace RMEngine
