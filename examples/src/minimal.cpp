#include <glgame2d/glgame2d.hpp>

constexpr float playerMoveSpeed = 300.0f;
constexpr int windowWidth = 640, windowHeight = 480;

int main()
{
    glgame2d::Window window{ windowWidth, windowHeight, "glgame2d" };
    glgame2d::Renderer renderer;
    glgame2d::Camera camera{{windowWidth, windowHeight}};
    glgame2d::Input input;
    
    glgame2d::Texture playerTexture{
        "assets/player.png",
        glgame2d::TextureConfig{ .filterMode = glgame2d::FilterMode::Nearest }
    };
    glgame2d::Sprite player{
        glm::vec2{  0.0f,  0.0f },
        glm::vec2{ 32.0f, 32.0f },
        &playerTexture
    };

    float deltaTime = 0.0f;
    glgame2d::Clock clock{ 60.0f };

    while (!window.shouldClose()) {
        glm::vec2 velocity{ 0.0f, 0.0f };
        input.begin(window);
        if (input.isHeld(glgame2d::Key::W))
            velocity.y -= playerMoveSpeed;
        if (input.isHeld(glgame2d::Key::A))
            velocity.x -= playerMoveSpeed;
        if (input.isHeld(glgame2d::Key::S))
            velocity.y += playerMoveSpeed;
        if (input.isHeld(glgame2d::Key::D))
            velocity.x += playerMoveSpeed;

        player.position += velocity * deltaTime;
        
        renderer.clear();
        renderer.beginScene(camera.getViewProjectionMatrix());
        renderer.drawSprite(player);

        window.swapBuffers();
        window.pollEvents();

        deltaTime = clock.tick();
    }
}
