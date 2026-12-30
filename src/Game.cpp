#include "glgame2d/Game.hpp"

#include <cassert>
#include <cmath>
#include <cstdlib>

#include "glgame2d/Clock.hpp"
#include "glgame2d/Input.hpp"
#include "glgame2d/Window.hpp"


namespace glgame2d {


int Game::run(float physicsRate, float maxDeltaTime)
{
    assert(physicsRate > 0.0f);
    assert(maxDeltaTime > 0.0f);

    const float initialMaxFrameRate = 60.0f;
    glgame2d::Clock clock(initialMaxFrameRate);
    glgame2d::Input input;
    
    const float fixedStepTime = 1.0f / physicsRate;
    float deltaTime = 0.0f;
    float accumulatedTime = 0.0f;

    while (!m_Window.shouldClose()) {
        // Refresh inputs
        m_Window.pollEvents();
        input.begin(m_Window);

        // Run fixed timestep updates
        accumulatedTime += deltaTime;
        while (accumulatedTime >= fixedStepTime) {
            fixedUpdate(input, fixedStepTime);
            accumulatedTime -= fixedStepTime;
        }

        // Run variable timestep updates
        update(input, deltaTime);

        // Render
        draw(accumulatedTime / fixedStepTime);
        m_Window.swapBuffers();
        
        // Sleep if framerate is capped and measure deltaTime
        if (m_MaxFrameRate > 0.0f) {
            clock.setTargetFPS(m_MaxFrameRate);
            deltaTime = fmin(clock.tick(), maxDeltaTime);
        } else {
            deltaTime = fmin(clock.tick(false), maxDeltaTime);
        }
    }

    return EXIT_SUCCESS;
}


} // namespace glgame2d
