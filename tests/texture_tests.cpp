#include <catch2/catch_test_macros.hpp>

#include <type_traits>

#include "common.hpp"
#include <glgame2d/OpenGL.hpp>
#include <glgame2d/Renderer.hpp>
#include <glgame2d/Texture.hpp>
#include <glgame2d/Window.hpp>


TEST_CASE("Texture loading", "[Texture]")
{
    glgame2d::Window window = makeWindow();
    glgame2d::Renderer renderer{};

    SECTION("Placeholder texture works")
    {
        glgame2d::Texture texture = glgame2d::Texture::makePlaceholder();
        REQUIRE(texture.textureID() != 0);
        REQUIRE(!texture.isLoaded());
    }

    SECTION("Loading Texture with nonexistent path makes placeholder")
    {
        glgame2d::Texture texture{ "this/path/is/invalid" };
        REQUIRE(texture.textureID() != 0);
        REQUIRE(!texture.isLoaded());
    }

    SECTION("Loading Texture with valid path gives valid texture ID")
    {
        glgame2d::Texture texture{ "assets/container.jpg" };
        REQUIRE(texture.textureID() != 0);
        REQUIRE(texture.isLoaded());

        GLint width = 0;
        texture.bind();
        glGetTexLevelParameteriv(GL_TEXTURE_2D, 0, GL_TEXTURE_WIDTH, &width);
        REQUIRE(width == 512);
    }
}

TEST_CASE("Texture isLoaded cases", "[Texture]")
{
    glgame2d::Window window = makeWindow();
    glgame2d::Renderer renderer{};

    SECTION("From raw pixels")
    {
        const uint8_t data[] = { 255 };
        glgame2d::Texture texture{glgame2d::Texture::InitFromPixelsParams{
            .width = 1,
            .height = 1,
            .pixelData = data,
            .dataFormat = glgame2d::DataFormat::RED,
            .internalFormat = glgame2d::InternalFormat::R8,
            .config = {}
        }};
        REQUIRE(texture.isLoaded());
    }

    SECTION("Default constructor")
    {
        REQUIRE(!glgame2d::Texture{}.isLoaded());
    }

    SECTION("Moved placeholder")
    {
        glgame2d::Texture placeholder = glgame2d::Texture::makePlaceholder();
        REQUIRE(!placeholder.isLoaded());

        glgame2d::Texture another = std::move(placeholder);
        REQUIRE(!placeholder.isLoaded());
        REQUIRE(!another.isLoaded());
    }
}

TEST_CASE("Texture semantics", "[Texture]")
{
    glgame2d::Window window = makeWindow();
    glgame2d::Renderer renderer{};
    
    SECTION("Texture should be move-only")
    {
        static_assert(std::is_nothrow_move_constructible_v<glgame2d::Texture>);
        static_assert(std::is_nothrow_move_assignable_v<glgame2d::Texture>);
        static_assert(!std::is_copy_constructible_v<glgame2d::Texture>);
        static_assert(!std::is_copy_assignable_v<glgame2d::Texture>);

        static_assert(!std::is_convertible_v<std::filesystem::path, glgame2d::Texture>);
    }

    SECTION("Move constructor")
    {
        glgame2d::Texture a{ "assets/container.jpg" };
        unsigned int movingID = a.textureID();
        REQUIRE(movingID != 0);
        REQUIRE(a.isLoaded());
        REQUIRE(a.width() == 512);
        REQUIRE(a.height() == 512);

        glgame2d::Texture b = std::move(a);
        REQUIRE(b.textureID() == movingID);
        REQUIRE(glIsTexture(movingID) == GL_TRUE);
        REQUIRE(a.textureID() == 0);

        REQUIRE(!a.isLoaded());
        REQUIRE(b.isLoaded());

        REQUIRE(a.width() == 0);
        REQUIRE(a.height() == 0);
        REQUIRE(b.width() == 512);
        REQUIRE(b.height() == 512);
    }

    SECTION("Move assignment operator")
    {
        glgame2d::Texture a{ "assets/container.jpg" };
        unsigned int movingID = a.textureID();
        REQUIRE(movingID != 0);
        REQUIRE(a.isLoaded());
        REQUIRE(a.width() == 512);
        REQUIRE(a.height() == 512);

        glgame2d::Texture b{ "assets/awesomeface.png" };
        unsigned int expiringID = b.textureID();
        REQUIRE(expiringID != 0);
        REQUIRE(b.isLoaded());
        REQUIRE(b.width() == 512);
        REQUIRE(b.height() == 512);

        b = std::move(a);
        REQUIRE(glIsTexture(expiringID) == GL_FALSE);
        REQUIRE(b.textureID() == movingID);
        REQUIRE(glIsTexture(movingID) == GL_TRUE);
        REQUIRE(a.textureID() == 0);

        REQUIRE(!a.isLoaded());
        REQUIRE(a.width() == 0);
        REQUIRE(a.height() == 0);
        
        REQUIRE(b.isLoaded());
        REQUIRE(b.width() == 512);
        REQUIRE(b.height() == 512);
    }

    SECTION("Texture resource should be freed when it goes out of scope")
    {
        unsigned int id = 0;
        {
            glgame2d::Texture texture{ "assets/container.jpg" };
            id = texture.textureID();
            REQUIRE(texture.textureID() != 0);
            REQUIRE(texture.isLoaded());
        }
    
        REQUIRE(glIsTexture(id) == GL_FALSE);
    }
}

TEST_CASE("Texture dimensions query", "[Texture]")
{
    glgame2d::Window window = makeWindow();
    glgame2d::Renderer renderer{};
    
    SECTION("Square texture")
    {
        glgame2d::Texture square{ "assets/container.jpg" };
        REQUIRE(square.width() == 512);
        REQUIRE(square.height() == 512);
    }
    
    SECTION("Non-square texture")
    {
        glgame2d::Texture rectangle{ "assets/rectangle.png" };
        REQUIRE(rectangle.width() == 64);
        REQUIRE(rectangle.height() == 32);
    }

    SECTION("Placeholder texture")
    {
        glgame2d::Texture rectangle = glgame2d::Texture::makePlaceholder();
        REQUIRE(rectangle.width() == 2);
        REQUIRE(rectangle.height() == 2);
    }
}
