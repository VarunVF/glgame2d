#include <cmath>
#include <format>
#include <string>

#include <glm/glm.hpp>

#include <glgame2d/glgame2d.hpp>
#include <glgame2d/logging.hpp>


constexpr int windowWidth = 640, windowHeight = 480;
constexpr float playerMoveSpeed = 300.0f;
constexpr float deadzone = 0.2f;
constexpr float cameraRate = 2.0f;
constexpr float textSize = 0.5f;
constexpr glm::vec3 textPosition{ 0.8f, -0.8f, 0.0f };
constexpr glm::vec4 textColor{ 1.0f, 1.0f, 1.0f, 0.5f };


bool isActionUpPressed(const glgame2d::Input& input)
{
    return input.isHeld(glgame2d::Key::W)
        || input.isHeld(glgame2d::GamepadButton::DpadUp)
        || input.getGamepadJoystickValue(glgame2d::GamepadJoystick::LeftY) < -deadzone;
}

bool isActionLeftPressed(const glgame2d::Input& input)
{
    return input.isHeld(glgame2d::Key::A)
        || input.isHeld(glgame2d::GamepadButton::DpadLeft)
        || input.getGamepadJoystickValue(glgame2d::GamepadJoystick::LeftX) < -deadzone;
}

bool isActionDownPressed(const glgame2d::Input& input)
{
    return input.isHeld(glgame2d::Key::S)
        || input.isHeld(glgame2d::GamepadButton::DpadDown)
        || input.getGamepadJoystickValue(glgame2d::GamepadJoystick::LeftY) > deadzone;
}

bool isActionRightPressed(const glgame2d::Input& input)
{
    return input.isHeld(glgame2d::Key::D)
        || input.isHeld(glgame2d::GamepadButton::DpadRight)
        || input.getGamepadJoystickValue(glgame2d::GamepadJoystick::LeftX) > deadzone;
}

float easeFactor(float deltaTime, float scale)
{
    return 1 - std::exp(-scale * deltaTime);
}

int main()
{
    // A Window is required before creating other objects (such as Renderer, Texture)
    glgame2d::Window window{ windowWidth, windowHeight, "glgame2d", glgame2d::Window::WINDOWED };
    window.setIcon("assets/container.jpg");
    window.enableVSync();
    
    glgame2d::Renderer renderer{};

    glgame2d::Camera camera{{windowWidth, windowHeight}};
    glgame2d::Camera hudCamera{{windowWidth, windowHeight}};
    glgame2d::Input input{};
    
    glgame2d::FontRenderer fontRenderer{};
    glgame2d::Font font{ "assets/arial.ttf", 64.0f };

    glgame2d::Texture playerTexture{ "assets/awesomeface.png" };
    glgame2d::Entity player{
        glgame2d::Sprite{
            glm::vec2{  0.0f,  0.0f },
            glm::vec2{ 32.0f, 32.0f },
            &playerTexture
        }
    };

    //glgame2d::Mixer mixer;
    //auto music = mixer.load("assets/898361_The-Disturbance.mp3");
    //mixer.play(music);

    glgame2d::Tilemap tilemap{ "assets/map/map.tmj" };
    if (!tilemap.isLoaded())
        glgame2d::logging::error("[game] Tilemap failed to load, check assets path");

    // The clock should start ticking right before the mainloop,
    // so that deltaTime excludes the initial loading.
    float deltaTime = 0.0f;
    glgame2d::Clock clock{ 60.0f };

    while (!window.shouldClose()) {
        auto [width, height] = window.getWindowSize();
        if (width > 0 && height > 0) {
            glm::vec2 viewportSize{ width, height };
            camera.setViewport(viewportSize);
            hudCamera.setViewport(viewportSize);
        }

        glm::vec2 movement{};
        input.begin(window);
        if (isActionRightPressed(input))
            movement.x += playerMoveSpeed;
        if (isActionLeftPressed(input))
            movement.x -= playerMoveSpeed;
        if (isActionUpPressed(input))
            movement.y -= playerMoveSpeed;
        if (isActionDownPressed(input))
            movement.y += playerMoveSpeed;

        player.update(deltaTime, tilemap, movement);
        
        glm::vec2 target = player.getSprite().position + player.getSprite().size / 2.0f;
        glm::vec2 cameraMovement = (target - camera.getPosition()) * easeFactor(deltaTime, cameraRate);
        camera.move(cameraMovement.x, cameraMovement.y);

        renderer.clear({ 0.0f, 0.0f, 0.0f, 1.0f });
        renderer.beginScene(camera.getViewProjectionMatrix());
        tilemap.render(renderer);
        renderer.drawSprite(player.getSprite());

        fontRenderer.drawBegin(window, hudCamera);
        std::string fpsString = std::format("{:.1f} FPS", 1.0 / deltaTime);
        fontRenderer.drawText(font, fpsString, textPosition, textColor, textSize);
        fontRenderer.renderFrame(font);

        window.swapBuffers();
        window.pollEvents();

        deltaTime = clock.tick(false);  // Whether to cap the framerate
    }
}
