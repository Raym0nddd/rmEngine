#include "inspector_panel.hpp"
#include "core/base/ptr_macro.hpp"
#include "framework/scene/scene_manager.hpp"
#include "framework/object/object.hpp"
#include "framework/component/component.hpp"

#include "imgui.h"

namespace RMEngine
{
    void InspectorPanel::init()
    {
        // 注册各个组件的UI绘制函数
        // 基本信息
        compDrawers[entt::type_id<GameObjectBaseComponent>().hash()] = [](Ptr<GameObject> obj)
        {
            bool isEnabled = obj->isEnabledSelf();
            if (ImGui::Checkbox("Enabled", &isEnabled))
            {
                obj->setEnabled(isEnabled);
            }

            char nameBuffer[256];
            strncpy(nameBuffer, obj->getName().c_str(), sizeof(nameBuffer));
            nameBuffer[sizeof(nameBuffer) - 1] = '\0';
            if (ImGui::InputText("Name", nameBuffer, sizeof(nameBuffer), ImGuiInputTextFlags_EnterReturnsTrue))
            {
                obj->setName(std::string(nameBuffer));
            }
            // 当输入框失去焦点且内容被修改时保存
            else if (ImGui::IsItemDeactivatedAfterEdit())
            {
                obj->setName(std::string(nameBuffer));
            }
        };

        // 变换组件
        compDrawers[entt::type_id<TransformComponent>().hash()] = [](Ptr<GameObject> obj)
        {
            ImGui::Text("Transform Component");
            auto& transform = obj->getComponent<TransformComponent>();
            ImGui::DragFloat3("Position", &transform.position[0], 0.1);
            glm::vec3 rotationEuler = transform.getRotationEuler();
            if (ImGui::DragFloat3("Rotation", &rotationEuler[0], 0.1))
            {
                transform.setRotationEuler(rotationEuler);
            }
            ImGui::DragFloat3("Scale", &transform.scale[0], 0.1);
        };

        compDrawers[entt::type_id<ScriptComponent>().hash()] = [](Ptr<GameObject> obj)
        {
            ImGui::Text("Script Component");
            auto& scriptComp = obj->getComponent<ScriptComponent>();
            ImGui::Text("Class Name: %s", scriptComp.className.c_str());
        };
        // TODO：补充其它的component绘制

    }

    void InspectorPanel::tick(float deltaTime)
    {
        auto curScene = SceneManager::getInstance().getCurrentScene();
        auto curSelectedObject = curScene->getSelectedObject();
        ImGui::Begin("Inspector");

        // 没有选中对象时，显示提示信息
        if (curSelectedObject == nullptr)
        {
            ImGui::Text("No object selected.");
            ImGui::End();
            return;
        }

        // 绘制各个组件
        auto& components = curSelectedObject->getComponents();
        for (const auto &componentType : components)
        {
            auto it = compDrawers.find(componentType.hash());
            if (it != compDrawers.end())
            {
                it->second(curSelectedObject);
                ImGui::Separator();
            }
        }

        ImGui::End();
    }

    void InspectorPanel::clear() {}
} // namespace RMEngine
