#include "glgame2d/Gamepad.hpp"

#include <cassert>
#include <cstddef>

#include <GLFW/glfw3.h>

#include "glgame2d/logging.hpp"


namespace glgame2d {


Gamepad::Gamepad()
    : m_OldState{}, m_NewState{}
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

        m_NewState[id].axes[GLFW_GAMEPAD_AXIS_LEFT_TRIGGER] = -1;
        m_NewState[id].axes[GLFW_GAMEPAD_AXIS_RIGHT_TRIGGER] = -1;
    }

    glfwSetJoystickCallback(eventCallback);
}

bool Gamepad::isPresent(int id)
{
    if (!validateID(id))
        return false;
    
    return glfwJoystickIsGamepad(id);
}

void Gamepad::begin()
{
    m_OldState = m_NewState;
    m_NewState = {};

    for (int id = firstGamepad; id < maxGamepads; id++)
    {
        if (glfwGetGamepadState(id, &m_NewState[id]) == GLFW_FALSE)
        {
            m_NewState[id].axes[GLFW_GAMEPAD_AXIS_LEFT_TRIGGER] = -1;
            m_NewState[id].axes[GLFW_GAMEPAD_AXIS_RIGHT_TRIGGER] = -1;
        }
    }
}

bool Gamepad::isButtonJustPressed(GamepadButton button, int id) const
{
    if (!validateID(id))
        return false;

    std::size_t index = static_cast<std::size_t>(button);
    return !m_OldState[id].buttons[index] && m_NewState[id].buttons[index];
}

bool Gamepad::isButtonJustReleased(GamepadButton button, int id) const
{
    if (!validateID(id))
        return false;
    
    std::size_t index = static_cast<std::size_t>(button);
    return m_OldState[id].buttons[index] && !m_NewState[id].buttons[index];
}

bool Gamepad::isButtonHeld(GamepadButton button, int id) const
{
    if (!validateID(id))
        return false;
    
    std::size_t index = static_cast<std::size_t>(button);
    return m_NewState[id].buttons[index];
}

float Gamepad::getJoystickValue(GamepadJoystick joystickAxis, int id) const
{
    if (!validateID(id))
        return 0.0f;

    std::size_t index = static_cast<std::size_t>(joystickAxis);
    return m_NewState[id].axes[index];
}

float Gamepad::getTriggerValue(GamepadTrigger trigger, int id) const
{
    if (!validateID(id))
        return 0.0f;

    std::size_t index = static_cast<std::size_t>(trigger);
    return (m_NewState[id].axes[index] + 1.0f) / 2.0f;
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
