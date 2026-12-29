#include <cmath>
#include <format>
#include <string>

#include <glm/glm.hpp>

#include <glgame2d/glgame2d.hpp>


constexpr float targetFPS = 60.0f;
constexpr float physicsRate = 60.0f;
constexpr int windowWidth = 640, windowHeight = 480;
constexpr int tileSize = 18;
constexpr float playerMoveSpeed = 150.0f;
constexpr float jumpSpeed = 260.0f;
constexpr float terminalVelocity = 400.0f;
constexpr float deadzone = 0.2f;
constexpr float cameraRate = 2.0f;
constexpr float textSize = 0.5f;
constexpr glm::vec3 textPosition{ 0.8f, -0.8f, 0.0f };
constexpr glm::vec4 textColor{ 1.0f, 1.0f, 1.0f, 0.5f };
constexpr glgame2d::Renderer::Color skyColor{ 0.53f, 0.75f, 0.92f, 1.0f };

// Sample pixel art with Nearest so it stays sharp.
constexpr glgame2d::TextureConfig pixelArt{ glgame2d::FilterMode::Nearest };


class PlatformerGame : public glgame2d::Game
{
public:
    PlatformerGame()
        : Game(windowWidth, windowHeight, "glgame2d", glgame2d::Window::WINDOWED)
    {
        window().setIcon("assets/player.png");
        
        camera.setZoom(2.0f);
        
        music.setLooping();
        mixer.play(music);

        if (!tilemap.isLoaded())
            glgame2d::logging::error("[game] Tilemap failed to load, check assets path");
    }

    void fixedUpdate(const glgame2d::Input& input, float step) override
    {
        glm::vec2 movement{};

        if (isActionRightPressed(input))
            movement.x += playerMoveSpeed;
        if (isActionLeftPressed(input))
            movement.x -= playerMoveSpeed;
        if (isActionUpPressed(input) && player.isOnFloor())
            player.setVelocityY(-jumpSpeed);
        if (isActionDownPressed(input))
            movement.y += playerMoveSpeed;

        player.update(step, tilemap, movement);

        glm::vec2 target = player.getSprite().position + player.getSprite().size / 2.0f;
        glm::vec2 cameraMovement = (target - camera.getPosition()) * easeFactor(step, cameraRate);
        camera.move(cameraMovement.x, cameraMovement.y);
    }

    void update(const glgame2d::Input& input, float deltaTime) override
    {
        auto [width, height] = window().getWindowSize();
        if (width > 0 && height > 0) {
            glm::vec2 viewportSize{ width, height };
            camera.setViewport(viewportSize);
            hudCamera.setViewport(viewportSize);
        }

        if (isActionToggleAudioPressed(input) && isMuted) {
            music.setVolume(1.0f);
            isMuted = false;
        }
        else if (isActionToggleAudioPressed(input)) {
            music.setVolume(0.0f);
            isMuted = true;
        }

        if (deltaTime > 0.0f)
            lastFrameTime = deltaTime;
    }

    void draw(float alpha) override
    {
        renderer.clear(skyColor);
        renderer.beginScene(camera.getViewProjectionMatrix());
        tilemap.render(renderer);
        renderer.drawSprite(player.getSprite());

        fontRenderer.drawBegin(window(), hudCamera);
        std::string fpsString = std::format("{:.1f} FPS", 1.0 / lastFrameTime);
        fontRenderer.drawText(font, fpsString, textPosition, textColor, textSize);
        fontRenderer.renderFrame(font);
    }

    static float easeFactor(float deltaTime, float scale)
    {
        return 1 - std::exp(-scale * deltaTime);
    }

    static bool isActionUpPressed(const glgame2d::Input& input)
    {
        return input.isHeld(glgame2d::Key::W)
            || input.isHeld(glgame2d::GamepadButton::DpadUp)
            || input.getGamepadJoystickValue(glgame2d::GamepadJoystick::LeftY) < -deadzone;
    }

    static bool isActionLeftPressed(const glgame2d::Input& input)
    {
        return input.isHeld(glgame2d::Key::A)
            || input.isHeld(glgame2d::GamepadButton::DpadLeft)
            || input.getGamepadJoystickValue(glgame2d::GamepadJoystick::LeftX) < -deadzone;
    }

    static bool isActionDownPressed(const glgame2d::Input& input)
    {
        return input.isHeld(glgame2d::Key::S)
            || input.isHeld(glgame2d::GamepadButton::DpadDown)
            || input.getGamepadJoystickValue(glgame2d::GamepadJoystick::LeftY) > deadzone;
    }

    static bool isActionRightPressed(const glgame2d::Input& input)
    {
        return input.isHeld(glgame2d::Key::D)
            || input.isHeld(glgame2d::GamepadButton::DpadRight)
            || input.getGamepadJoystickValue(glgame2d::GamepadJoystick::LeftX) > deadzone;
    }

    static bool isActionToggleAudioPressed(const glgame2d::Input& input)
    {
        return input.isJustPressed(glgame2d::Key::M);
    }

private:
    glgame2d::Renderer renderer;
    glgame2d::FontRenderer fontRenderer;

    glgame2d::Font font{ "assets/open_sans.ttf", 64.0f };

    glgame2d::Camera camera{{windowWidth, windowHeight}};
    glgame2d::Camera hudCamera{{windowWidth, windowHeight}};

    glgame2d::Texture playerTexture{ "assets/player.png", pixelArt };
    glgame2d::Entity player{
        glgame2d::Sprite{
            glm::vec2{ 5 * tileSize, 4 * tileSize },  // on the first grass ledge
            glm::vec2{ tileSize, tileSize },
            &playerTexture
        },
        600.0f,  // gravity (engine default)
        terminalVelocity
    };

    bool isMuted = false;
    glgame2d::Mixer mixer;
    glgame2d::Sound music = mixer.load("assets/time_for_adventure.mp3");

    glgame2d::Tilemap tilemap{ "assets/map/map.tmj", pixelArt };

    float lastFrameTime = 1.0f / targetFPS;
};


int main()
{
    PlatformerGame game;
    return glgame2d::run(game, physicsRate);
}
