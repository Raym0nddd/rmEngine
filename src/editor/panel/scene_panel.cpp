#include "scene_panel.hpp"
#include "function/render/render_system.hpp"
#include "function/render/render_camera.hpp"
#include "framework/scene/scene_manager.hpp"
#include "framework/object/object.hpp"
#include "framework/component/component.hpp"
#include "resource/asset_manager.hpp"
#include "function/render/render_resource.hpp"

#include <imgui.h>
#include <ImGuizmo.h>
#include <glm/gtc/type_ptr.hpp>

namespace RMEngine
{
    void ScenePanel::init()
    {
        m_frameTexture = RenderSystem::getInstance().getFrameTexture();

        m_pauseIconPath = AssetManager::getInstance().getAssetPath(AssetType::Icon, "pause.png");
        m_playIconPath = AssetManager::getInstance().getAssetPath(AssetType::Icon, "play.png");
        m_pauseIconTexture = RenderResource::getInstance().createTexture2D(m_pauseIconPath);
        m_playIconTexture = RenderResource::getInstance().createTexture2D(m_playIconPath);
    }

    // TODO：拆分成若干函数
    void ScenePanel::tick(float deltaTime)
    {
        ImGui::Begin("Scene", nullptr, ImGuiWindowFlags_NoScrollbar);

        // 绘制Scene窗口上方控制PlayMode的ImageButton
        ImGui::BeginChild("PlayControl", ImVec2(ImGui::GetContentRegionAvail().x, 50), false, ImGuiWindowFlags_NoScrollbar);

        // 计算ImageButton居中位置
        float availableWidth = ImGui::GetContentRegionAvail().x;
        float cursorStartX = ImGui::GetCursorPosX();
        ImGui::SetCursorPosX((availableWidth - m_iconSize) * 0.5f);
        // 根据播放模式选择图标，假设 playIconTexture 和 pauseIconTexture 是已定义的纹理 ID
        auto &sceneManager = SceneManager::getInstance();
        auto icon = sceneManager.isPlayMode() ? m_pauseIconTexture : m_playIconTexture;

        if (ImGui::ImageButton("PlayModeIcon", static_cast<ImTextureID>(icon.getId()), ImVec2(m_iconSize, m_iconSize)))
        {
            auto preMode = sceneManager.isPlayMode();
            sceneManager.setPlayMode(!preMode);
        }
        // 恢复原始 CursorPosX（非必要，根据需求调整）
        ImGui::SetCursorPosX(cursorStartX);
        ImGui::EndChild();

        // 绘制场景窗口
        auto sceneSize = ImGui::GetContentRegionAvail();
        ImVec2 uv0(0, 1), uv1(1, 0);
        // TODO: 修改uv使其不发生畸变，并提供一套像素坐标转换机制，以进行Object Pickup
        ImGui::Image((ImTextureID)m_frameTexture, sceneSize, uv0, uv1);

        // 如果处于Play模式，则不允许SceneCamera控制和Gizmo显示
        if (SceneManager::getInstance().isPlayMode())
        {
            ImGui::End();
            return;
        }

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

        auto scene = SceneManager::getInstance().getCurrentScene();
        auto selectedGo = scene->getSelectedObject();
        // 绘制ImGuizmo
        // FIXME：ImGuizmo的视口应该和FrameBuffer的视口对齐
        if (selectedGo != nullptr && selectedGo->isEnabled())
        {
            // LOG_DEBUG_CORE("ScenePanel: Gizmo Draw!");
            ImGuizmo::SetOrthographic(false);
            ImGuizmo::SetDrawlist();
            ImGuizmo::SetRect(ImGui::GetWindowPos().x, ImGui::GetWindowPos().y, sceneSize.x, sceneSize.y);
            auto camera = RenderSystem::getInstance().getMainCamera();
            auto view = camera.getViewMatrix();
            auto projection = camera.getProjectionMatrix();

            auto &transformComp = selectedGo->getComponent<TransformComponent>();
            auto model = transformComp.getTransformMatrix();
            ImGuizmo::Manipulate(glm::value_ptr(view), glm::value_ptr(projection), m_GuizmoOperation, m_GuizmoMode, glm::value_ptr(model));

            // 使用QWE按键分别控制平移、旋转和缩放
            if (ImGui::IsKeyPressed(ImGuiKey_Q) && !m_isFocusMode)
            {
                m_GuizmoOperation = ImGuizmo::OPERATION::TRANSLATE;
                LOG_DEBUG_CORE("ScenePanel: Gizmo Operation: Translate!");
            }
            else if (ImGui::IsKeyPressed(ImGuiKey_W) && !m_isFocusMode)
            {
                m_GuizmoOperation = ImGuizmo::OPERATION::ROTATE;
                LOG_DEBUG_CORE("ScenePanel: Gizmo Operation: Rotate!");
            }
            else if (ImGui::IsKeyPressed(ImGuiKey_E) && !m_isFocusMode)
            {
                m_GuizmoOperation = ImGuizmo::OPERATION::SCALE;
                LOG_DEBUG_CORE("ScenePanel: Gizmo Operation: Scale!");
            }

            // 实时更改Component的Transform数据
            // TODO: 根据控制键，可以改变更改的snap值（如按shift旋转45°等）
            if (ImGuizmo::IsUsing() && !m_isFocusMode)
            {
                glm::vec3 translation, rotationEuler, scale;
                ImGuizmo::DecomposeMatrixToComponents(glm::value_ptr(model), glm::value_ptr(translation), glm::value_ptr(rotationEuler), glm::value_ptr(scale));
                transformComp.position = translation;
                glm::vec3 originRotation = transformComp.getRotationEuler();
                auto deltaRotation = rotationEuler - originRotation;
                // Cherno：避免万向锁
                transformComp.setRotationEuler(originRotation + deltaRotation);
                transformComp.scale = scale;
            }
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
