#include <glgame2d/Camera.hpp>
#include <glgame2d/Font.hpp>
#include <glgame2d/FontRenderer.hpp>
#include <glgame2d/Game.hpp>
#include <glgame2d/Window.hpp>
#include <glgame2d/Renderer.hpp>


constexpr int windowWidth = 800, windowHeight = 600;
constexpr float fontSize = 64.0f;
constexpr glgame2d::Renderer::Color background{ 0.2f, 0.2f, 0.2f, 1.0f };


class FontExampleGame : public glgame2d::Game
{
public:
    FontExampleGame()
        : Game(windowWidth, windowHeight, "Font rendering example")
    {
        window().enableVSync();
    }

    void draw(float alpha) override
    {
        renderer.clear(background);
        renderer.beginScene(camera.getViewProjectionMatrix());

        fontRenderer.drawBegin(window(), camera);
        fontRenderer.drawText(sans, "Font rendering example", { -0.8f, 0.4f, 0.0f }, { 0.9f, 0.2f, 0.3f, 1.0f }, 1.0f);
        fontRenderer.drawText(sans, "This is some text rendered in OpenGL.", { -1.0f, 0.0f, 0.0f }, { 1.0f, 1.0f, 1.0f, 1.0f }, 0.7f);
        fontRenderer.drawText(sans, "The color of text can be changed too!", { -0.5f, -0.4f, 0.0f }, { 0.1f, 0.5f, 1.0f, 1.0f }, 0.5f);
        fontRenderer.drawText(sans, "This is a \nNewline demo", { -0.9f, -0.7f, 0.0f }, { 0.7f, 0.8f, 0.0f, 1.0f }, 0.6f);
        fontRenderer.renderFrame(sans);

        fontRenderer.drawBegin(window(), camera);
        fontRenderer.drawText(roboto, "Here's another font", { 0.0f, -0.7f, 0.0f }, { 0.8f, 0.5f, 0.4f, 1.0f }, 0.4f);
        fontRenderer.renderFrame(roboto);
    }

private:
    glgame2d::Renderer renderer{};
    glgame2d::Camera camera{{windowWidth, windowHeight}};
    glgame2d::FontRenderer fontRenderer{};
    glgame2d::Font sans{ "assets/open_sans.ttf", fontSize };
    glgame2d::Font roboto{ "assets/roboto_mono.ttf", fontSize };
};


int main()
{
    FontExampleGame game;
    return game.run();
}
