#include "glgame2d/Mouse.hpp"


namespace glgame2d {


Mouse::Mouse()
    : m_OldButtons{}, m_NewButtons{}
{
}

void Mouse::begin(const Window& window)
{
    m_OldButtons = m_NewButtons;
    m_NewButtons = 0;

    for (int i = 0; i < ButtonLast + 1; i++)
        m_NewButtons[i] = glfwGetMouseButton(window.getGLFWWindow(), i) == GLFW_PRESS;
}

bool Mouse::isButtonJustPressed(Button button) const
{
    return !m_OldButtons[button] && m_NewButtons[button];
}

bool Mouse::isButtonJustReleased(Button button) const
{
    return m_OldButtons[button] && !m_NewButtons[button];
}

bool Mouse::isButtonHeld(Button button) const
{
    return m_NewButtons[button];
}

Mouse::Position Mouse::getPosition(const Window& window) const
{
    Position position{};
    glfwGetCursorPos(window.getGLFWWindow(), &position.xpos, &position.ypos);
    return position;
}


} // namespace glgame2d
