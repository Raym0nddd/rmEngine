#pragma once

#include "../object/object.hpp"

#include <memory>

namespace RMEngine
{
    class GameObject;

    class Component
    {
    public:
        Component() = default;
        virtual ~Component() {};

        // Component实例化后的钩子函数
        virtual void onInstanced(std::weak_ptr<GameObject> parent_object)
        {
            m_parent_object = parent_object;
        }

        virtual void tick(float deltaTime) {};

        bool isDirty()
        {
            return m_is_dirty;
        }

        void setDirtyFlag(bool value)
        {
            m_is_dirty = value;
        }

        bool m_can_tick_in_editor_mode = false;
    
    protected:
        std::weak_ptr<GameObject> m_parent_object;

        // 标识是否dirty，以此同步给Physics组件
        bool m_is_dirty = false;
        bool m_is_scale_dirty = false;
    };


} // namespace RMEngine