#pragma once

#include <array>
#include <cstddef>
#include <source_location>

#include <GLFW/glfw3.h>

#include "glgame2d/ButtonState.hpp"


namespace glgame2d {


enum class GamepadButton {
    A           = GLFW_GAMEPAD_BUTTON_A,
    B           = GLFW_GAMEPAD_BUTTON_B,
    X           = GLFW_GAMEPAD_BUTTON_X,
    Y           = GLFW_GAMEPAD_BUTTON_Y,
    LeftBumper  = GLFW_GAMEPAD_BUTTON_LEFT_BUMPER,
    RightBumper = GLFW_GAMEPAD_BUTTON_RIGHT_BUMPER,
    Back        = GLFW_GAMEPAD_BUTTON_BACK,
    Start       = GLFW_GAMEPAD_BUTTON_START,
    Guide       = GLFW_GAMEPAD_BUTTON_GUIDE,
    LeftThumb   = GLFW_GAMEPAD_BUTTON_LEFT_THUMB,
    RightThumb  = GLFW_GAMEPAD_BUTTON_RIGHT_THUMB,
    DpadUp      = GLFW_GAMEPAD_BUTTON_DPAD_UP,
    DpadRight   = GLFW_GAMEPAD_BUTTON_DPAD_RIGHT,
    DpadDown    = GLFW_GAMEPAD_BUTTON_DPAD_DOWN,
    DpadLeft    = GLFW_GAMEPAD_BUTTON_DPAD_LEFT,
    Last        = DpadLeft,

    Cross       = A,
    Circle      = B,
    Square      = X,
    Triangle    = Y,
};

enum class GamepadJoystick {
    LeftX  = GLFW_GAMEPAD_AXIS_LEFT_X,
    LeftY  = GLFW_GAMEPAD_AXIS_LEFT_Y,
    RightX = GLFW_GAMEPAD_AXIS_RIGHT_X,
    RightY = GLFW_GAMEPAD_AXIS_RIGHT_Y,
};

enum class GamepadTrigger {
    LeftTrigger  = GLFW_GAMEPAD_AXIS_LEFT_TRIGGER,
    RightTrigger = GLFW_GAMEPAD_AXIS_RIGHT_TRIGGER,
};


/**
 * @brief Handles input from recognised gamepad controllers.
 * 
 * @note If a connected device is not recognised, its inputs will read as if
 * they were at rest. Use `isPresent` to check if a device is a recognised
 * gamepad controller.
 * 
 * To support input from multiple gamepads, methods accept an optional `id`
 * parameter which represents the specific gamepad to test. This value must be
 * an integer in the range [0, `maxGamepads`).
 */
class Gamepad
{
public:
    static constexpr int firstGamepad = GLFW_JOYSTICK_1;
    static constexpr int lastGamepad  = GLFW_JOYSTICK_LAST;
    static constexpr int maxGamepads  = lastGamepad + 1;
    static constexpr int buttonCount  = static_cast<int>(GamepadButton::Last) + 1;
    static constexpr int axisCount    = 6;

private:
    using AxisState = std::array<float, axisCount>;

public:
    Gamepad();

    /**
     * @brief Whether a recognised gamepad controller is connected for input
     */
    static bool isPresent(int id = 0);

    /**
     * @brief Read the latest gamepad state. Call once per frame.
     * Must be called before checking button or joystick states.
     */
    void refresh();

    bool isButtonJustPressed(GamepadButton button, int id = 0) const;
    bool isButtonJustPressedInStep(GamepadButton button, int id = 0) const;
    bool isButtonJustReleased(GamepadButton button, int id = 0) const;
    bool isButtonJustReleasedInStep(GamepadButton button, int id = 0) const;
    bool isButtonHeld(GamepadButton button, int id = 0) const;

    /**
     * @brief Get the value of a given joystick axis on the gamepad
     * 
     * Joystick values increase rightwards and downwards, where 0 represents
     * the at-rest position.
     * 
     * @return The value of the joystick axis in the range [-1, 1].
     */
    float getJoystickValue(GamepadJoystick joystickAxis, int id = 0) const;

    /**
     * @brief Get the value of a given trigger on the gamepad
     * 
     * Trigger values increase the further the trigger is pressed, where 0
     * represents the trigger at rest and 1 represents a fully pressed trigger.
     * 
     * @return The value of the trigger in the range [0, 1].
     */
    float getTriggerValue(GamepadTrigger trigger, int id = 0) const;

    void clearPending();

private:
    static void eventCallback(int id, int event);
    static bool validateID(int id,
        std::source_location location = std::source_location::current());

private:
    std::array<ButtonState<buttonCount>, maxGamepads> m_GamepadButtons;
    std::array<AxisState, maxGamepads> m_GamepadAxes;
};


} // namespace glgame2d
