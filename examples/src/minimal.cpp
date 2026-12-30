#include <glgame2d/glgame2d.hpp>

constexpr float playerMoveSpeed = 300.0f;
constexpr int windowWidth = 640, windowHeight = 480;

class MinimalGame : public glgame2d::Game
{
public:
    MinimalGame()
        : Game(windowWidth, windowHeight, "Minimal example") {}
    
    void update(const glgame2d::Input& input, float deltaTime) override
    {
        float velocity = 0.0f;
        if (input.isHeld(glgame2d::Key::Left))
            velocity -= playerMoveSpeed;
        if (input.isHeld(glgame2d::Key::Right))
            velocity += playerMoveSpeed;

        player.position.x += velocity * deltaTime;
    }

    void draw(float alpha) override
    {
        renderer.clear();
        renderer.beginScene(camera.getViewProjectionMatrix());
        renderer.drawSprite(player);
    }

private:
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
};


int main()
{
    MinimalGame game;
    return game.run();
}
