#pragma once

#include "glgame2d/Input.hpp"
#include "glgame2d/Window.hpp"


namespace glgame2d {


class Game
{
public:
    Game(int width, int height, const char* title, Window::WindowType windowType)
        : m_Window(width, height, title, windowType), m_MaxFrameRate(0.0f)
    {
        m_Window.enableVSync();
    }

    virtual ~Game() {};
    
    Game(const Game&) = delete;
    Game& operator=(const Game&) = delete;

    virtual void fixedUpdate(const glgame2d::Input& input, float step) {};
    virtual void update(const glgame2d::Input& input, float deltaTime) {};
    virtual void draw(float alpha) = 0;

    const Window& window() const { return m_Window; };
    Window& window() { return m_Window; };
    float getMaxFrameRate() const { return m_MaxFrameRate; };
    void setMaxFrameRate(float frameRate) { m_MaxFrameRate = frameRate; };

private:
    Window m_Window;
    float m_MaxFrameRate;
};

/**
 * @brief Run the main loop of the game.
 * 
 * @param physicsRate how often to run fixed steps for physics, in Hz
 * @param maxDeltaTime upper limit for deltaTime in seconds, to prevent lag spikes from advancing the game too far
 * @return exit code
 */
int run(Game& game, float physicsRate, float maxDeltaTime = 0.1f);


} // namespace glgame2d
