#pragma once

#include "glgame2d/Input.hpp"
#include "glgame2d/Window.hpp"


namespace glgame2d {


class Game
{
public:
    Game(int width, int height, const char* title, Window::WindowType windowType = glgame2d::Window::WINDOWED)
        : m_Window(width, height, title, windowType), m_MaxFrameRate(0.0f)
    {
        m_Window.enableVSync();
    }

    virtual ~Game() {};
    
    Game(const Game&) = delete;
    Game& operator=(const Game&) = delete;

    /**
     * @brief Run a fixed timestep update. Called zero or more times per frame.
     *
     * @param step the time between fixed steps, in seconds
     *
     * @note Input::isJustPressed() and Input::isJustReleased() are not yet
     * reliable here. A press can be missed or seen more than once.
     */
    virtual void fixedUpdate(const glgame2d::Input& input, float step) {}

    /**
     * @brief Run a variable timestep update. Called once per frame.
     *
     * @param deltaTime the time since the last frame, in seconds, capped at
     * the maxDeltaTime passed to run()
     */
    virtual void update(const glgame2d::Input& input, float deltaTime) {}

    /**
     * @brief Render to the screen. Must not change game state.
     *
     * @param alpha how far we are from the previous fixed step to the current
     * one, in the range [0, 1). Blend between those two states for smooth
     * motion, or ignore it to draw the current state.
     */
    virtual void draw(float alpha) = 0;

    /**
    * @brief Run the main loop of the game.
    * 
    * @param physicsRate how often to run fixed steps for physics, in Hz
    * @param maxDeltaTime upper limit for deltaTime in seconds, to prevent lag spikes from advancing the game too far
    * @return exit code
    */
    int run(float physicsRate = 60.0f, float maxDeltaTime = 0.1f);

    const Window& window() const { return m_Window; };
    Window& window() { return m_Window; };
    float getMaxFrameRate() const { return m_MaxFrameRate; };
    void setMaxFrameRate(float frameRate) { m_MaxFrameRate = frameRate; };

private:
    Window m_Window;
    float m_MaxFrameRate;
};


} // namespace glgame2d
