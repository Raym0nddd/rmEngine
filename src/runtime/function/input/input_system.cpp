#include "input_system.hpp"
#include "function/window/window_system.hpp"

#include <GLFW/glfw3.h>
#include <glm/glm.hpp>

namespace RMEngine
{
    void InputSystem::init(){}

    // TODO: 要考虑ImGui的输入处理冲突
    void InputSystem::tick(float deltaTime)
    {
        auto* window = WindowSystem::getInstance().getWindow();
        double x, y;
        glfwGetCursorPos(window, &x, &y);
        m_mouseDelta = {static_cast<float>(x) - m_mousePosition.x, static_cast<float>(y) - m_mousePosition.y};
        m_mousePosition = {static_cast<float>(x), static_cast<float>(y)};
    }

    void InputSystem::shutdown(){}

    bool InputSystem::isKeyDown(const KeyCode keyCode)
    {
        auto* window = WindowSystem::getInstance().getWindow();
        auto state = glfwGetKey(window, static_cast<int>(keyCode));
        return state == GLFW_PRESS;
    }

    bool InputSystem::isKeyUp(const KeyCode keyCode)
    {
        auto* window = WindowSystem::getInstance().getWindow();
        auto state = glfwGetKey(window, static_cast<int>(keyCode));
        return state == GLFW_RELEASE;
    }

    glm::vec2 InputSystem::getMousePosition()
    {
        return m_mousePosition;
    }

    glm::vec2 InputSystem::getMouseDelta()
    {
        return m_mouseDelta;
    }

    bool InputSystem::isMouseButtonDown(const MouseButton button)
    {
        auto* window = WindowSystem::getInstance().getWindow();
        auto state = glfwGetMouseButton(window, static_cast<int>(button));
        return state == GLFW_PRESS;
    }

    bool InputSystem::isMouseButtonUp(const MouseButton button)
    {
        auto* window = WindowSystem::getInstance().getWindow();
        auto state = glfwGetMouseButton(window, static_cast<int>(button));
        return state == GLFW_RELEASE;
    }

} // namespace RMEngine
