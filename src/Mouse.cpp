#include "glgame2d/Mouse.hpp"

#include <bitset>
#include <cstddef>

#include <GLFW/glfw3.h>


namespace glgame2d {


Mouse::Mouse()
    : m_Buttons()
{
}

void Mouse::refresh(const Window& window)
{
    std::bitset<bitCount> held;
    for (int i = 0; i < static_cast<int>(MouseButton::Last) + 1; i++)
        held[i] = glfwGetMouseButton(window.getGLFWWindow(), i) == GLFW_PRESS;

    m_Buttons.refresh(held);
}

bool Mouse::isButtonJustPressed(MouseButton button) const
{
    return m_Buttons.isJustPressed(static_cast<std::size_t>(button));
}

bool Mouse::isButtonJustPressedInStep(MouseButton button) const
{
    return m_Buttons.isJustPressedInStep(static_cast<std::size_t>(button));
}

bool Mouse::isButtonJustReleased(MouseButton button) const
{
    return m_Buttons.isJustReleased(static_cast<std::size_t>(button));
}

bool Mouse::isButtonJustReleasedInStep(MouseButton button) const
{
    return m_Buttons.isJustReleasedInStep(static_cast<std::size_t>(button));
}

bool Mouse::isButtonHeld(MouseButton button) const
{
    return m_Buttons.isHeld(static_cast<std::size_t>(button));
}

MousePosition Mouse::getPosition(const Window& window) const
{
    MousePosition position{};
    glfwGetCursorPos(window.getGLFWWindow(), &position.xpos, &position.ypos);
    return position;
}

void Mouse::clearPending()
{
    m_Buttons.clearPending();
}


} // namespace glgame2d
