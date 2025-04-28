#pragma once
#include "editor_panel_base.hpp"
#include "core/base/ptr_macro.hpp"

#include <unordered_map>
#include <functional>
#include <entt/entt.hpp>

namespace RMEngine
{
    class GameObject;
    class InspectorPanel : public PanelBase
    {
    public:
        InspectorPanel() = default;
        ~InspectorPanel() = default;

        void init() override;
        void tick(float deltaTime) override;
        void clear() override;

    private:
        // 存储各组件的Ui绘制函数
        std::unordered_map<entt::id_type, std::function<void(Ptr<GameObject>)>> compDrawers;
    };
} // namespace RMEngine
