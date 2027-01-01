#include <catch2/catch_test_macros.hpp>

#include <bitset>

#include "glgame2d/ButtonState.hpp"


TEST_CASE("Button state does not drop or repeat inputs", "[ButtonState]")
{
    glgame2d::ButtonState<2> buttons;
    std::bitset<2> inputs;
    inputs.set(0);

    // First round of inputs
    buttons.refresh(inputs);

    // Simulate first fixed step
    REQUIRE(buttons.isJustPressedInStep(0));
    REQUIRE_FALSE(buttons.isJustPressedInStep(1));
    REQUIRE_FALSE(buttons.isJustReleasedInStep(0));
    REQUIRE_FALSE(buttons.isJustReleasedInStep(1));
    REQUIRE(buttons.isHeld(0));
    REQUIRE_FALSE(buttons.isHeld(1));
    buttons.clearPending();

    // Simulate second fixed step
    REQUIRE_FALSE(buttons.isJustPressedInStep(0));
    REQUIRE_FALSE(buttons.isJustPressedInStep(1));
    REQUIRE_FALSE(buttons.isJustReleasedInStep(0));
    REQUIRE_FALSE(buttons.isJustReleasedInStep(1));
    REQUIRE(buttons.isHeld(0));  // remains as held in this frame
    REQUIRE_FALSE(buttons.isHeld(1));
    buttons.clearPending();
}

TEST_CASE("A press is seen by exactly one fixed step and one frame", "[ButtonState]")
{
    glgame2d::ButtonState<2> buttons;
    std::bitset<2> held;
    held.set(0);

    // Frame with no fixed steps
    buttons.refresh(held);
    REQUIRE(buttons.isJustPressed(0));
    REQUIRE(buttons.isHeld(0));

    // Frame with two fixed steps, button still held
    buttons.refresh(held);
    REQUIRE(buttons.isJustPressedInStep(0));
    buttons.clearPending();
    REQUIRE_FALSE(buttons.isJustPressedInStep(0));
    buttons.clearPending();
    REQUIRE_FALSE(buttons.isJustPressed(0));
    REQUIRE(buttons.isHeld(0));

    // The other button is unaffected
    REQUIRE_FALSE(buttons.isJustPressed(1));
    REQUIRE_FALSE(buttons.isHeld(1));
}

TEST_CASE("A release is seen by exactly one fixed step and one frame", "[ButtonState]")
{
    glgame2d::ButtonState<2> buttons;
    std::bitset<2> held;
    held.set(0);

    // Button is pressed, no fixed step runs yet
    buttons.refresh(held);
    REQUIRE(buttons.isJustPressed(0));
    REQUIRE(buttons.isHeld(0));

    // Frame with two fixed steps, button is released
    buttons.refresh(std::bitset<2>{});
    REQUIRE(buttons.isJustReleasedInStep(0));
    buttons.clearPending();
    REQUIRE_FALSE(buttons.isJustReleasedInStep(0));
    buttons.clearPending();
    REQUIRE(buttons.isJustReleased(0));
    REQUIRE_FALSE(buttons.isHeld(0));

    // The other button is unaffected
    REQUIRE_FALSE(buttons.isJustPressed(1));
    REQUIRE_FALSE(buttons.isJustReleased(1));
    REQUIRE_FALSE(buttons.isHeld(1));
}

TEST_CASE("A quick tap's press and release are each seen once per frame and step", "[ButtonState]")
{
    // The button goes down and up again before any fixed step runs.
    glgame2d::ButtonState<2> buttons;
    std::bitset<2> keyUp;
    std::bitset<2> keyDown;
    keyDown.set(0);

    // Frames

    buttons.refresh(keyDown);
    REQUIRE(buttons.isJustPressed(0));
    REQUIRE(buttons.isHeld(0));
    REQUIRE_FALSE(buttons.isJustReleased(0));
    REQUIRE_FALSE(buttons.isJustPressed(1));  // other button unaffected
    REQUIRE_FALSE(buttons.isJustReleased(1));
    REQUIRE_FALSE(buttons.isHeld(1));

    buttons.refresh(keyUp);
    REQUIRE(buttons.isJustReleased(0));
    REQUIRE_FALSE(buttons.isJustPressed(0));
    REQUIRE_FALSE(buttons.isHeld(0));
    REQUIRE_FALSE(buttons.isJustPressed(1));  // other button unaffected
    REQUIRE_FALSE(buttons.isJustReleased(1));
    REQUIRE_FALSE(buttons.isHeld(1));

    buttons.refresh(keyUp);
    REQUIRE_FALSE(buttons.isJustReleased(0));
    REQUIRE_FALSE(buttons.isJustPressed(0));
    REQUIRE_FALSE(buttons.isHeld(0));
    REQUIRE_FALSE(buttons.isJustPressed(1));  // other button unaffected
    REQUIRE_FALSE(buttons.isJustReleased(1));
    REQUIRE_FALSE(buttons.isHeld(1));

    // Fixed steps (these run in the third frame)

    REQUIRE(buttons.isJustPressedInStep(0));
    REQUIRE(buttons.isJustReleasedInStep(0));
    REQUIRE_FALSE(buttons.isHeld(0));
    REQUIRE_FALSE(buttons.isJustPressedInStep(1));  // other button unaffected
    REQUIRE_FALSE(buttons.isJustReleasedInStep(1));
    REQUIRE_FALSE(buttons.isHeld(1));
    buttons.clearPending();

    REQUIRE_FALSE(buttons.isJustPressedInStep(0));
    REQUIRE_FALSE(buttons.isJustReleasedInStep(0));
    REQUIRE_FALSE(buttons.isHeld(0));
    REQUIRE_FALSE(buttons.isJustPressedInStep(1));  // other button unaffected
    REQUIRE_FALSE(buttons.isJustReleasedInStep(1));
    REQUIRE_FALSE(buttons.isHeld(1));
    buttons.clearPending();
}
