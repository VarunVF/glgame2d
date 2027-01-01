#include <catch2/catch_test_macros.hpp>
#include <catch2/generators/catch_generators.hpp>

#include "common.hpp"
#include <glgame2d/Gamepad.hpp>


TEST_CASE("A missing gamepad reads as at rest", "[Gamepad]")
{
    using glgame2d::GamepadButton;
    using glgame2d::GamepadJoystick;
    using glgame2d::GamepadTrigger;

    glgame2d::Window window = makeWindow();
    constexpr int id = glgame2d::Gamepad::lastGamepad;
    if (glgame2d::Gamepad::isPresent(id))
        SKIP("A gamepad is connected at the last ID");

    // The state must be at rest both before and after the first refresh()
    const bool callRefresh = GENERATE(false, true);
    CAPTURE(callRefresh);

    glgame2d::Gamepad gamepad;
    if (callRefresh)
        gamepad.refresh();

    SECTION("Buttons read as at rest")
    {
        for (GamepadButton button : {
            GamepadButton::A,
            GamepadButton::B,
            GamepadButton::X,
            GamepadButton::Y,
            GamepadButton::LeftBumper,
            GamepadButton::RightBumper,
            GamepadButton::Back,
            GamepadButton::Start,
            GamepadButton::Guide,
            GamepadButton::LeftThumb,
            GamepadButton::RightThumb,
            GamepadButton::DpadUp,
            GamepadButton::DpadRight,
            GamepadButton::DpadDown,
            GamepadButton::DpadLeft,
        }) {
            CAPTURE(button);
            CHECK(!gamepad.isButtonHeld(button, id));
        }
    }

    SECTION("Triggers read as at rest")
    {
        CHECK(gamepad.getTriggerValue(GamepadTrigger::LeftTrigger, id) == 0.0f);
        CHECK(gamepad.getTriggerValue(GamepadTrigger::RightTrigger, id) == 0.0f);
    }

    SECTION("Joysticks read as at rest")
    {
        CHECK(gamepad.getJoystickValue(GamepadJoystick::LeftX, id) == 0.0f);
        CHECK(gamepad.getJoystickValue(GamepadJoystick::LeftY, id) == 0.0f);
        CHECK(gamepad.getJoystickValue(GamepadJoystick::RightX, id) == 0.0f);
        CHECK(gamepad.getJoystickValue(GamepadJoystick::RightY, id) == 0.0f);
    }
}
