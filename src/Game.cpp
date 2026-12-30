#include "glgame2d/Game.hpp"

#include <cassert>
#include <cmath>
#include <cstdlib>

#ifdef __EMSCRIPTEN__
#include <emscripten/html5.h>
#endif  // __EMSCRIPTEN__

#include "glgame2d/Clock.hpp"
#include "glgame2d/Input.hpp"
#include "glgame2d/Window.hpp"


namespace glgame2d {


struct RunData {
    Game& game;
    Clock clock;
    Input input;
    const float fixedStepTime;
    const float maxDeltaTime;
    float deltaTime;
    float accumulatedTime;
};


static void runFrame(void* arg)
{
    RunData* data = static_cast<RunData*>(arg);

    Game& game = data->game;
    Clock& clock = data->clock;
    Input& input = data->input;
    Window& window = data->game.window();
    const float& fixedStepTime = data->fixedStepTime;
    const float& maxDeltaTime = data->maxDeltaTime;
    float& deltaTime = data->deltaTime;
    float& accumulatedTime = data->accumulatedTime;

    // Refresh inputs
    window.pollEvents();
    input.begin(window);

    // Run fixed timestep updates
    accumulatedTime += deltaTime;
    while (accumulatedTime >= fixedStepTime) {
        game.fixedUpdate(input, fixedStepTime);
        accumulatedTime -= fixedStepTime;
    }

    // Run variable timestep updates
    game.update(input, deltaTime);

    // Render
    game.draw(accumulatedTime / fixedStepTime);
    window.swapBuffers();
    
    // Sleep if framerate is capped and measure deltaTime
#ifdef __EMSCRIPTEN__
    // The browser controls the timing for web.
    deltaTime = fmin(clock.tick(false), maxDeltaTime);
#else
    if (game.getMaxFrameRate() > 0.0f) {
        clock.setTargetFPS(game.getMaxFrameRate());
        deltaTime = fmin(clock.tick(), maxDeltaTime);
    } else {
        deltaTime = fmin(clock.tick(false), maxDeltaTime);
    }
#endif  // __EMSCRIPTEN__
}

int Game::run(float physicsRate, float maxDeltaTime)
{
    assert(physicsRate > 0.0f);
    assert(maxDeltaTime > 0.0f);

    constexpr float initialMaxFrameRate = 60.0f;
    RunData data {
        .game = *this,
        .clock = Clock{initialMaxFrameRate},
        .input = Input{},
        .fixedStepTime = 1.0f / physicsRate,
        .maxDeltaTime = maxDeltaTime,
        .deltaTime = 0.0f,
        .accumulatedTime = 0.0f,
    };

#ifdef __EMSCRIPTEN__
    // FPS is set to 0 to use the browser’s requestAnimationFrame mechanism.
    emscripten_set_main_loop_arg(runFrame, &data, 0, true);
#else
    while (!m_Window.shouldClose()) {
        runFrame(&data);
    }
#endif  // __EMSCRIPTEN__

    return EXIT_SUCCESS;
}


} // namespace glgame2d
