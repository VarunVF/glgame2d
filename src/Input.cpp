#include "glgame2d/Input.hpp"


namespace glgame2d {


Input::Input()
    : m_Gamepad(), m_Keyboard(), m_Mouse(), m_InFixedStep(false)
{
}

void Input::refresh(const Window& window)
{
    m_Gamepad.refresh();
    m_Keyboard.refresh(window);
    m_Mouse.refresh(window);
}


void Input::beginFixedStep()
{
    m_InFixedStep = true;
}

void Input::endFixedStep()
{
    m_InFixedStep = false;
    
    m_Gamepad.clearPending();
    m_Keyboard.clearPending();
    m_Mouse.clearPending();
}


bool Input::isJustPressed(Key key) const
{
    if (m_InFixedStep)
        return m_Keyboard.isKeyJustPressedInStep(key);
    else
        return m_Keyboard.isKeyJustPressed(key);
}

bool Input::isJustReleased(Key key) const
{
    if (m_InFixedStep)
        return m_Keyboard.isKeyJustReleasedInStep(key);
    else
        return m_Keyboard.isKeyJustReleased(key);
}

bool Input::isHeld(Key key) const
{
    return m_Keyboard.isKeyHeld(key);
}


bool Input::isJustPressed(MouseButton button) const
{
    if (m_InFixedStep)
        return m_Mouse.isButtonJustPressedInStep(button);
    else
        return m_Mouse.isButtonJustPressed(button);
}

bool Input::isJustReleased(MouseButton button) const
{
    if (m_InFixedStep)
        return m_Mouse.isButtonJustReleasedInStep(button);
    else
        return m_Mouse.isButtonJustReleased(button);
}

bool Input::isHeld(MouseButton button) const
{
    return m_Mouse.isButtonHeld(button);
}

MousePosition Input::getMousePosition(const Window& window) const
{
    return m_Mouse.getPosition(window);
}


bool Input::isGamepadPresent(int id) const
{
    return m_Gamepad.isPresent(id);
}

bool Input::isJustPressed(GamepadButton button, int id) const
{
    if (m_InFixedStep)
        return m_Gamepad.isButtonJustPressedInStep(button, id);
    else
        return m_Gamepad.isButtonJustPressed(button, id);
}

bool Input::isJustReleased(GamepadButton button, int id) const
{
    if (m_InFixedStep)
        return m_Gamepad.isButtonJustReleasedInStep(button, id);
    else
        return m_Gamepad.isButtonJustReleased(button, id);
}

bool Input::isHeld(GamepadButton button, int id) const
{
    return m_Gamepad.isButtonHeld(button, id);
}

float Input::getGamepadJoystickValue(GamepadJoystick joystickAxis, int id) const
{
    return m_Gamepad.getJoystickValue(joystickAxis, id);
}

float Input::getGamepadTriggerValue(GamepadTrigger trigger, int id) const
{
    return m_Gamepad.getTriggerValue(trigger, id);
}


} // namespace glgame2d
