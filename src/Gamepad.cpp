#include "glgame2d/Gamepad.hpp"

#include <bitset>
#include <cassert>
#include <cstddef>

#include <GLFW/glfw3.h>

#include "glgame2d/logging.hpp"


namespace glgame2d {


Gamepad::Gamepad()
    : m_GamepadButtons(), m_GamepadAxes()
{
    for (int id = firstGamepad; id < maxGamepads; id++)
    {
        if (glfwJoystickIsGamepad(id))
        {
            const char* name = glfwGetGamepadName(id);
            if (name != nullptr)
                logging::info("[Gamepad] Device ID {} connected: {}", id, name);
            else
                logging::info("[Gamepad] Device ID {} connected", id);
        }
        else if (glfwJoystickPresent(id))
        {
            const char* name = glfwGetJoystickName(id);
            if (name != nullptr)
                logging::warn("[Gamepad] Device ID {} has no known gamepad mapping: {}", id, name);
            else
                logging::warn("[Gamepad] Device ID {} has no known gamepad mapping", id);
        }

        m_GamepadAxes[id][GLFW_GAMEPAD_AXIS_LEFT_TRIGGER]  = -1;
        m_GamepadAxes[id][GLFW_GAMEPAD_AXIS_RIGHT_TRIGGER] = -1;
    }

    glfwSetJoystickCallback(eventCallback);
}

bool Gamepad::isPresent(int id)
{
    if (!validateID(id))
        return false;
    
    return glfwJoystickIsGamepad(id);
}

void Gamepad::refresh()
{
    for (int id = firstGamepad; id < maxGamepads; id++)
    {
        GLFWgamepadstate state;
        if (glfwGetGamepadState(id, &state) == GLFW_FALSE)
        {
            state = {};
            state.axes[GLFW_GAMEPAD_AXIS_LEFT_TRIGGER]  = -1;
            state.axes[GLFW_GAMEPAD_AXIS_RIGHT_TRIGGER] = -1;
        }
        
        std::bitset<buttonCount> held;
        for (std::size_t i = 0; i < buttonCount; i++)
            held[i] = state.buttons[i];
        m_GamepadButtons[id].refresh(held);

        for (std::size_t i = 0; i < axisCount; i++)
            m_GamepadAxes[id][i] = state.axes[i];
    }
}

bool Gamepad::isButtonJustPressed(GamepadButton button, int id) const
{
    if (!validateID(id))
        return false;

    return m_GamepadButtons[id].isJustPressed(static_cast<std::size_t>(button));
}

bool Gamepad::isButtonJustPressedInStep(GamepadButton button, int id) const
{
    if (!validateID(id))
        return false;

    return m_GamepadButtons[id].isJustPressedInStep(static_cast<std::size_t>(button));
}

bool Gamepad::isButtonJustReleased(GamepadButton button, int id) const
{
    if (!validateID(id))
        return false;

    return m_GamepadButtons[id].isJustReleased(static_cast<std::size_t>(button));
}

bool Gamepad::isButtonJustReleasedInStep(GamepadButton button, int id) const
{
    if (!validateID(id))
        return false;

    return m_GamepadButtons[id].isJustReleasedInStep(static_cast<std::size_t>(button));
}

bool Gamepad::isButtonHeld(GamepadButton button, int id) const
{
    if (!validateID(id))
        return false;
    
    return m_GamepadButtons[id].isHeld(static_cast<std::size_t>(button));
}

float Gamepad::getJoystickValue(GamepadJoystick joystickAxis, int id) const
{
    if (!validateID(id))
        return 0.0f;

    std::size_t index = static_cast<std::size_t>(joystickAxis);
    return m_GamepadAxes[id][index];
}

float Gamepad::getTriggerValue(GamepadTrigger trigger, int id) const
{
    if (!validateID(id))
        return 0.0f;

    std::size_t index = static_cast<std::size_t>(trigger);
    return (m_GamepadAxes[id][index] + 1.0f) / 2.0f;
}

void Gamepad::clearPending()
{
    for (auto& gamepad : m_GamepadButtons)
        gamepad.clearPending();
}


void Gamepad::eventCallback(int id, int event)
{
    if (glfwJoystickIsGamepad(id) && event == GLFW_CONNECTED)
    {
        const char* name = glfwGetGamepadName(id);
        if (name != nullptr)
            logging::info("[Gamepad] Device ID {} connected: {}", id, name);
        else
            logging::info("[Gamepad] Device ID {} connected", id);
    }
    else if (event == GLFW_CONNECTED)
    {
        const char* name = glfwGetJoystickName(id);
        if (name != nullptr)
            logging::warn("[Gamepad] Device ID {} has no known gamepad mapping: {}", id, name);
        else
            logging::warn("[Gamepad] Device ID {} has no known gamepad mapping", id);
    }
    else if (event == GLFW_DISCONNECTED)
    {
        logging::info("[Gamepad] Device ID {} disconnected", id);
    }
}

bool Gamepad::validateID(int id, std::source_location location)
{
    bool isValid = (id >= 0 && id < maxGamepads);
    assert(isValid && "Invalid gamepad ID");
    
    static bool hasWarned = false;
    if (!isValid && !hasWarned)
    {
        logging::warn(
            "[Gamepad] {} was called with an invalid ID {}, valid IDs are in [{}, {})",
            location.function_name(), id, firstGamepad, maxGamepads);
        hasWarned = true;
    }

    return isValid;
}


} // namespace glgame2d
