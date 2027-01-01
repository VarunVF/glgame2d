#include "glgame2d/Keyboard.hpp"

#include <bitset>
#include <cstddef>

#include <GLFW/glfw3.h>


namespace glgame2d {


Keyboard::Keyboard()
    : m_Keys()
{
}

void Keyboard::refresh(const Window& window)
{
    std::bitset<bitCount> held;
    for (int i = 0; i < static_cast<int>(Key::Last) + 1; i++)
        held[i] = glfwGetKey(window.getGLFWWindow(), i) == GLFW_PRESS;
    
    m_Keys.refresh(held);
}

bool Keyboard::isKeyJustPressed(Key key) const
{
    return m_Keys.isJustPressed(static_cast<std::size_t>(key));
}

bool Keyboard::isKeyJustPressedInStep(Key key) const
{
    return m_Keys.isJustPressedInStep(static_cast<std::size_t>(key));
}

bool Keyboard::isKeyJustReleased(Key key) const
{
    return m_Keys.isJustReleased(static_cast<std::size_t>(key));
}

bool Keyboard::isKeyJustReleasedInStep(Key key) const
{
    return m_Keys.isJustReleasedInStep(static_cast<std::size_t>(key));
}

bool Keyboard::isKeyHeld(Key key) const
{
    return m_Keys.isHeld(static_cast<std::size_t>(key));
}

void Keyboard::clearPending()
{
    m_Keys.clearPending();
}


} // namespace glgame2d
