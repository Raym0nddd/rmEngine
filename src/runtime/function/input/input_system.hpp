#pragma once
#include "key_code.hpp"
#include "mouse_code.hpp"
#include "core/base/singleton_wrapper.hpp"

#include <glm/glm.hpp>


namespace RMEngine
{
    class InputSystem : public Singleton<InputSystem>
    {
    public:
        void init();
        void tick(float deltaTime);
        void shutdown();

        bool isKeyDown(KeyCode keyCode);
        bool isKeyUp(KeyCode keyCode);
        bool isMouseButtonDown(MouseButton button);
        bool isMouseButtonUp(MouseButton button);
        glm::vec2 getMousePosition();
        glm::vec2 getMouseDelta();

    private:
        glm::vec2 m_mousePosition = {0.0f, 0.0f};
        glm::vec2 m_mouseDelta = {0.0f, 0.0f};
    };

} // namespace RMEngine