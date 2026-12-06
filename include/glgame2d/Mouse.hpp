#pragma once

#include <bitset>

#include <GLFW/glfw3.h>

#include "glgame2d/Window.hpp"


namespace glgame2d {


class Mouse
{
public:
    enum Button {
        Button1      = GLFW_MOUSE_BUTTON_1,
        Button2      = GLFW_MOUSE_BUTTON_2,
        Button3      = GLFW_MOUSE_BUTTON_3,
        Button4      = GLFW_MOUSE_BUTTON_4,
        Button5      = GLFW_MOUSE_BUTTON_5,
        Button6      = GLFW_MOUSE_BUTTON_6,
        Button7      = GLFW_MOUSE_BUTTON_7,
        Button8      = GLFW_MOUSE_BUTTON_8,
        ButtonLast   = GLFW_MOUSE_BUTTON_LAST,
        ButtonLeft   = Button1,
        ButtonRight  = Button2,
        ButtonMiddle = Button3,
    };

    struct Position {
        double xpos, ypos;
    };

public:
    Mouse();

    void begin(const Window& window);

    bool isButtonJustPressed(Button button) const;
    bool isButtonJustReleased(Button button) const;
    bool isButtonHeld(Button button) const;

    Position getPosition(const Window& window) const;

private:
    std::bitset<ButtonLast + 1> m_OldButtons;
    std::bitset<ButtonLast + 1> m_NewButtons;
};


} // namespace glgame2d
