#pragma once

#include "glgame2d/Keyboard.hpp"
#include "glgame2d/Mouse.hpp"
#include "glgame2d/Window.hpp"


namespace glgame2d {


class Input
{
public:
    using Key = Keyboard::Key;
    using MouseButton = Mouse::Button;
    using MousePosition = Mouse::Position;

public:
    Input();

    void begin(const Window& window);

    bool isJustPressed(Key key) const;
    bool isJustReleased(Key key) const;
    bool isHeld(Key key) const;

    bool isJustPressed(MouseButton key) const;
    bool isJustReleased(MouseButton key) const;
    bool isHeld(MouseButton key) const;

    MousePosition getMousePosition(const Window& window) const;

private:
    Keyboard m_Keyboard;
    Mouse m_Mouse;
};


} // namespace glgame2d
