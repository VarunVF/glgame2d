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

    for (int i = 0; i < KeyLast + 1; i++)
        m_NewKeys[i] = glfwGetKey(window.getGLFWWindow(), i) == GLFW_PRESS;
}

bool Keyboard::isKeyJustPressed(Key key) const
{
    return !m_OldKeys[key] && m_NewKeys[key];
}

bool Keyboard::isKeyJustReleased(Key key) const
{
    return m_OldKeys[key] && !m_NewKeys[key];
}

bool Keyboard::isKeyHeld(Key key) const
{
    return m_NewKeys[key];
}


} // namespace glgame2d
