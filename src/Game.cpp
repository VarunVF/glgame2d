#include "glgame2d/Game.hpp"

#include <cmath>
#include <cstdlib>

#include "glgame2d/Clock.hpp"
#include "glgame2d/Input.hpp"
#include "glgame2d/Window.hpp"


namespace glgame2d {


int run(Game& game, float physicsRate, float maxDeltaTime)
{
    glgame2d::Window& window = game.window();
    glgame2d::Clock clock(60.0f);
    glgame2d::Input input;
 
    const float fixedStepTime = 1.0f / physicsRate;
    float deltaTime = 0.0f;
    float accumulatedTime = 0.0f;

    while (!window.shouldClose()) {
        input.begin(window);

        accumulatedTime += deltaTime;
        while (accumulatedTime >= fixedStepTime) {
            game.fixedUpdate(input, fixedStepTime);
            accumulatedTime -= fixedStepTime;
        }

        game.update(input, deltaTime);

        game.draw();
        window.swapBuffers();
        window.pollEvents();
        
        if (game.getMaxFrameRate() > 0.0f) {
            clock.setTargetFPS(game.getMaxFrameRate());
            deltaTime = fmin(clock.tick(), maxDeltaTime);
        } else {
            deltaTime = fmin(clock.tick(false), maxDeltaTime);
        }
    }

    return EXIT_SUCCESS;
}


} // namespace glgame2d
