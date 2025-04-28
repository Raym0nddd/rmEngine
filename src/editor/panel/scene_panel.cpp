#include "scene_panel.hpp"
#include "function/render/render_system.hpp"
#include "function/render/render_camera.hpp"
#include "imgui.h"

namespace RMEngine
{
    void ScenePanel::init()
    {
        m_frameTexture = RenderSystem::getInstance().getFrameTexture();
    }

    void ScenePanel::tick(float deltaTime)
    {
        ImGui::Begin("Scene", nullptr, ImGuiWindowFlags_NoScrollbar);
        auto sceneSize = ImGui::GetContentRegionAvail();
        ImVec2 uv0(0, 1), uv1(1, 0);
        ImGui::Image((ImTextureID)m_frameTexture, sceneSize, uv0, uv1);

        // auto frame_id = DebugTool::frameCount;
        // LOG_DEBUG_CORE("ScenePanel: isWindowFocused: {}, isWindowHovered: {}, isMouseDown: {}",
                    //   ImGui::IsWindowFocused(), ImGui::IsWindowHovered(), ImGui::IsMouseDown(ImGuiMouseButton_Right));
        // 只有在聚焦且右键点击下，才会进入SceneCamera的控制模式
        if (!m_isFocusMode &&
            ImGui::IsWindowHovered() &&
            ImGui::IsMouseDown(ImGuiMouseButton_Right))
        {
            // LOG_DEBUG_CORE("ScenePanel: frame_id: {}; Enter SceneCamera Control Mode!", frame_id);
            m_isFocusMode = true;
            ImGui::SetWindowFocus("Scene");
            WindowSystem::getInstance().setFocusMode(true);
        }
        // 在控制模式中，如果鼠标右键抬起，则退出控制模式
        else if (m_isFocusMode && (!ImGui::IsMouseDown(ImGuiMouseButton_Right)))
        {
            // LOG_DEBUG_CORE("ScenePanel: frame_id: {}; Exit SceneCamera Control Mode!", frame_id);
            m_isFocusMode = false;
            WindowSystem::getInstance().setFocusMode(false);
        }
        else if (m_isFocusMode)
        {
            auto mouseDelta = ImGui::GetIO().MouseDelta;
            float veticleScroll = ImGui::GetIO().MouseWheel;
            // LOG_DEBUG_CORE("ScenePanel: SceneCamera Control Mode!");
            // LOG_DEBUG_CORE("ScenePanel: MouseDelta: ({}, {}), VeticleScroll: {}", mouseDelta.x, mouseDelta.y, veticleScroll);

            RenderSystem::getInstance().setCameraRotation(mouseDelta.x, -mouseDelta.y);
            RenderSystem::getInstance().setCameraZoom(veticleScroll);
            handleKeyboardInput();
        }

        ImGui::End();
    }

    void ScenePanel::handleKeyboardInput()
    {
        if (ImGui::IsKeyDown(ImGuiKey_W))
        {
            RenderSystem::getInstance().setCameraMovingState(Camera::CameraMovement::Forward);
        }
        if (ImGui::IsKeyDown(ImGuiKey_S))
        {
            RenderSystem::getInstance().setCameraMovingState(Camera::CameraMovement::Backward);
        }
        if (ImGui::IsKeyDown(ImGuiKey_A))
        {
            RenderSystem::getInstance().setCameraMovingState(Camera::CameraMovement::Left);
        }
        if (ImGui::IsKeyDown(ImGuiKey_D))
        {
            RenderSystem::getInstance().setCameraMovingState(Camera::CameraMovement::Right);
        }
        if (ImGui::IsKeyDown(ImGuiKey_Q))
        {
            RenderSystem::getInstance().setCameraMovingState(Camera::CameraMovement::Up);
        }
        if (ImGui::IsKeyDown(ImGuiKey_E))
        {
            RenderSystem::getInstance().setCameraMovingState(Camera::CameraMovement::Down);
        }
        if (ImGui::IsKeyDown(ImGuiKey_LeftShift))
        {
            RenderSystem::getInstance().setCameraAcceleration(true);
        }
    }

    void ScenePanel::clear()
    {
    }
} // namespace RMEngine
