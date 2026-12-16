#pragma once

#include "glgame2d/Gamepad.hpp"
#include "glgame2d/Keyboard.hpp"
#include "glgame2d/Mouse.hpp"
#include "glgame2d/Window.hpp"


namespace glgame2d {


class Input
{
public:
    Input();

    void begin(const Window& window);

    bool isJustPressed(Key key) const;
    bool isJustReleased(Key key) const;
    bool isHeld(Key key) const;

    bool isJustPressed(MouseButton button) const;
    bool isJustReleased(MouseButton button) const;
    bool isHeld(MouseButton button) const;
    MousePosition getMousePosition(const Window& window) const;

    bool isGamepadPresent() const;
    bool isJustPressed(GamepadButton button) const;
    bool isJustReleased(GamepadButton button) const;
    bool isHeld(GamepadButton button) const;
    float getGamepadJoystickValue(GamepadJoystick joystickAxis) const;
    float getGamepadTriggerValue(GamepadTrigger trigger) const;

private:
    Gamepad m_Gamepad;
    Keyboard m_Keyboard;
    Mouse m_Mouse;
};


} // namespace glgame2d
