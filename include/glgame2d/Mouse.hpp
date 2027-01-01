#pragma once

#include <cstddef>

#include <GLFW/glfw3.h>

#include "glgame2d/ButtonState.hpp"
#include "glgame2d/Window.hpp"


namespace glgame2d {


enum class MouseButton {
    B1     = GLFW_MOUSE_BUTTON_1,
    B2     = GLFW_MOUSE_BUTTON_2,
    B3     = GLFW_MOUSE_BUTTON_3,
    B4     = GLFW_MOUSE_BUTTON_4,
    B5     = GLFW_MOUSE_BUTTON_5,
    B6     = GLFW_MOUSE_BUTTON_6,
    B7     = GLFW_MOUSE_BUTTON_7,
    B8     = GLFW_MOUSE_BUTTON_8,
    Last   = GLFW_MOUSE_BUTTON_LAST,
    Left   = B1,
    Right  = B2,
    Middle = B3,
};

struct MousePosition {
    double xpos, ypos;
};

class Mouse
{
public:
    Mouse();

    void refresh(const Window& window);

    bool isButtonJustPressed(MouseButton button) const;
    bool isButtonJustPressedInStep(MouseButton button) const;
    bool isButtonJustReleased(MouseButton button) const;
    bool isButtonJustReleasedInStep(MouseButton button) const;
    bool isButtonHeld(MouseButton button) const;

    MousePosition getPosition(const Window& window) const;

    void clearPending();

private:
    static constexpr std::size_t bitCount = static_cast<std::size_t>(MouseButton::Last) + 1;

private:
    ButtonState<bitCount> m_Buttons;
};


} // namespace glgame2d
