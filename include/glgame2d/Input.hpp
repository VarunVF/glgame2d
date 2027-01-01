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

    void refresh(const Window& window);

    void beginFixedStep();
    void endFixedStep();

    bool isJustPressed(Key key) const;
    bool isJustReleased(Key key) const;
    bool isHeld(Key key) const;

    bool isJustPressed(MouseButton button) const;
    bool isJustReleased(MouseButton button) const;
    bool isHeld(MouseButton button) const;
    MousePosition getMousePosition(const Window& window) const;

    bool isGamepadPresent(int id = 0) const;
    bool isJustPressed(GamepadButton button, int id = 0) const;
    bool isJustReleased(GamepadButton button, int id = 0) const;
    bool isHeld(GamepadButton button, int id = 0) const;
    float getGamepadJoystickValue(GamepadJoystick joystickAxis, int id = 0) const;
    float getGamepadTriggerValue(GamepadTrigger trigger, int id = 0) const;

private:
    Gamepad m_Gamepad;
    Keyboard m_Keyboard;
    Mouse m_Mouse;
    bool m_InFixedStep;
};


} // namespace glgame2d
