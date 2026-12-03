#include <format>
#include <string>

#include <glgame2d/glgame2d.hpp>
#include <glm/glm.hpp>


int main(void)
{
    // A Window is required before creating other objects (such as Renderer, Texture)
    glgame2d::Window window{ 640, 480, "glgame2d", glgame2d::Window::WINDOWED };
    window.setIcon("assets/container.jpg");
    window.enableVSync();
    
    glgame2d::Renderer renderer{};

    glgame2d::Camera camera{{640, 480}};
    glgame2d::Camera hudCamera{{640, 480}};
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
    
    // The clock should start ticking right before the mainloop,
    // so that deltaTime excludes the initial loading.
    float deltaTime = 0.0f;
    glgame2d::Clock clock{ 60.0f };

    while (!window.shouldClose()) {
        constexpr float PLAYER_MOVE_SPEED = 300.0f;
        constexpr float CAMERA_EASING = 30.0f;
        constexpr float TEXT_SIZE = 0.5f;
        constexpr glm::vec3 TEXT_POSITION{ 0.8f, -0.8f, 0.0f };
        constexpr glm::vec4 TEXT_COLOR{ 1.0f, 1.0f, 1.0f, 0.5f };

        auto [width, height] = window.getWindowSize();
        if (width > 0 && height > 0) {
            glm::vec2 viewportSize{ width, height };
            camera.setViewport(viewportSize);
            hudCamera.setViewport(viewportSize);
        }

        glm::vec2 movement{};
        input.begin(window);
        if (input.isHeld(glgame2d::Keyboard::KEY_D))
            movement.x += PLAYER_MOVE_SPEED;
        if (input.isHeld(glgame2d::Keyboard::KEY_A))
            movement.x -= PLAYER_MOVE_SPEED;
        if (input.isHeld(glgame2d::Keyboard::KEY_W))
            movement.y -= PLAYER_MOVE_SPEED;
        if (input.isHeld(glgame2d::Keyboard::KEY_S))
            movement.y += PLAYER_MOVE_SPEED;

        player.update(deltaTime, tilemap, movement);
        glm::vec2 target = player.getSprite().position + player.getSprite().size / 2.0f;
        glm::vec2 camPosition = camera.getPosition();
        camera.setPosition(camPosition + ((target - camPosition) / CAMERA_EASING));

        renderer.clear({ 0.0f, 0.0f, 0.0f, 1.0f });
        renderer.beginScene(camera.getViewProjectionMatrix());
        tilemap.render(renderer);
        renderer.drawSprite(player.getSprite());

        fontRenderer.drawBegin(window, hudCamera);
        std::string fpsString = std::format("{:.1f} FPS", 1.0 / deltaTime);
        fontRenderer.drawText(font, fpsString, TEXT_POSITION, TEXT_COLOR, TEXT_SIZE);
        fontRenderer.renderFrame(font);

        window.swapBuffers();
        window.pollEvents();

        deltaTime = clock.tick(false);  // Whether to cap the framerate
    }
}
