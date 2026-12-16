#include "glgame2d/Mouse.hpp"

#include <cstddef>


namespace glgame2d {


Mouse::Mouse()
    : m_OldButtons{}, m_NewButtons{}
{
}

void Mouse::begin(const Window& window)
{
    m_OldButtons = m_NewButtons;
    m_NewButtons = 0;

    for (int i = 0; i < static_cast<int>(MouseButton::Last) + 1; i++)
        m_NewButtons[i] = glfwGetMouseButton(window.getGLFWWindow(), i) == GLFW_PRESS;
}

bool Mouse::isButtonJustPressed(MouseButton button) const
{
    std::size_t index = static_cast<std::size_t>(button);
    return !m_OldButtons[index] && m_NewButtons[index];
}

bool Mouse::isButtonJustReleased(MouseButton button) const
{
    std::size_t index = static_cast<std::size_t>(button);
    return m_OldButtons[index] && !m_NewButtons[index];
}

bool Mouse::isButtonHeld(MouseButton button) const
{
    std::size_t index = static_cast<std::size_t>(button);
    return m_NewButtons[index];
}

MousePosition Mouse::getPosition(const Window& window) const
{
    MousePosition position{};
    glfwGetCursorPos(window.getGLFWWindow(), &position.xpos, &position.ypos);
    return position;
}


} // namespace glgame2d
