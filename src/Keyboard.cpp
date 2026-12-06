#include "glgame2d/Keyboard.hpp"

#include <GLFW/glfw3.h>


namespace glgame2d {


Keyboard::Keyboard()
    : m_OldKeys{}, m_NewKeys{}
{
}

void Keyboard::begin(const Window& window)
{
    m_OldKeys = m_NewKeys;
    m_NewKeys = 0;

    for (int i = 0; i < static_cast<int>(Key::Last) + 1; i++)
        m_NewKeys[i] = glfwGetKey(window.getGLFWWindow(), i) == GLFW_PRESS;
}

bool Keyboard::isKeyJustPressed(Key key) const
{
    std::size_t index = static_cast<std::size_t>(key);
    return !m_OldKeys[index] && m_NewKeys[index];
}

bool Keyboard::isKeyJustReleased(Key key) const
{
    std::size_t index = static_cast<std::size_t>(key);
    return m_OldKeys[index] && !m_NewKeys[index];
}

bool Keyboard::isKeyHeld(Key key) const
{
    std::size_t index = static_cast<std::size_t>(key);
    return m_NewKeys[index];
}


} // namespace glgame2d
