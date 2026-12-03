#include <catch2/catch_test_macros.hpp>

#include <glgame2d/OpenGL.hpp>

#include <glgame2d/Camera.hpp>
#include <glgame2d/Font.hpp>
#include <glgame2d/GLCall.hpp>
#include <glgame2d/Window.hpp>

#include "common.hpp"


TEST_CASE("Valid font path loads", "[Font]")
{
    glgame2d::Window window = makeWindow();
    glgame2d::Camera camera{ glm::vec2{ 640.0f, 480.0f } };

    glgame2d::Font font{ "assets/consola.ttf", 64.0f };
    REQUIRE(font.textureID() != 0);
    REQUIRE(font.isLoaded());
}

TEST_CASE("Font texture clamps to edge", "[Font]")
{
    glgame2d::Window window = makeWindow();
    glgame2d::Camera camera{ glm::vec2{ 640.0f, 480.0f } };

    LogCapture capture{};
    glgame2d::Font font{ "assets/consola.ttf", 64.0f };
    REQUIRE(font.textureID() != 0);
    REQUIRE(font.isLoaded());

    GLint wrapS, wrapT;
    GLCall( glBindTexture(GL_TEXTURE_2D, font.textureID()) );
    GLCall( glGetTexParameteriv(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, &wrapS) );
    GLCall( glGetTexParameteriv(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, &wrapT) );
    GLCall( glBindTexture(GL_TEXTURE_2D, 0) );

    REQUIRE(wrapS == GL_CLAMP_TO_EDGE);
    REQUIRE(wrapT == GL_CLAMP_TO_EDGE);
}

TEST_CASE("Font texture uses the given config", "[Font]")
{
    glgame2d::Window window = makeWindow();
    glgame2d::Camera camera{ glm::vec2{ 640.0f, 480.0f } };

    glgame2d::TextureConfig config{
        glgame2d::FilterMode::Nearest,
        glgame2d::WrapMode::ClampToEdge,
    };
    glgame2d::Font font{ "assets/consola.ttf", 64.0f, config };
    REQUIRE(font.isLoaded());

    GLint minFilter, magFilter;
    GLCall( glBindTexture(GL_TEXTURE_2D, font.textureID()) );
    GLCall( glGetTexParameteriv(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, &minFilter) );
    GLCall( glGetTexParameteriv(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, &magFilter) );
    GLCall( glBindTexture(GL_TEXTURE_2D, 0) );

    REQUIRE(minFilter == GL_NEAREST);
    REQUIRE(magFilter == GL_NEAREST);
}

TEST_CASE("Font failures log error and creates fallback texture", "[Font]")
{
    glgame2d::Window window = makeWindow();
    glgame2d::Camera camera{ glm::vec2{ 640.0f, 480.0f } };

    SECTION("Nonexistent path")
    {
        LogCapture capture;
        glgame2d::Font font{ "this/font/is/invalid", 64.0f };
        REQUIRE(capture.str().find("Failed to load") != std::string::npos);
        REQUIRE(font.textureID() != 0);
        REQUIRE(!font.isLoaded());
    }

    SECTION("Empty file")
    {
        LogCapture capture;
        glgame2d::Font font{ "assets/empty.ttf", 64.0f };
        REQUIRE(capture.str().find("Failed to load") != std::string::npos);
        REQUIRE(font.textureID() != 0);
        REQUIRE(!font.isLoaded());
    }

    SECTION("Non-font file")
    {
        LogCapture capture{};
        glgame2d::Font font{ "assets/container.jpg", 64.0f };
        REQUIRE(capture.str().find("Failed to load") != std::string::npos);
        REQUIRE(font.textureID() != 0);
        REQUIRE(!font.isLoaded());
    }

    SECTION("Font packing failure")
    {
        LogCapture capture{};
        glgame2d::Font font{ "assets/consola.ttf", 400.0f };  // load a large size to fail
        REQUIRE(capture.str().find("Glyphs do not fit") != std::string::npos);
        REQUIRE(font.textureID() != 0);
        REQUIRE(!font.isLoaded());
    }
}
