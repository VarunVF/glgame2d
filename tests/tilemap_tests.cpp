#include <catch2/catch_test_macros.hpp>

#include <string>

#include "common.hpp"
#include <glgame2d/Camera.hpp>
#include <glgame2d/GLCall.hpp>
#include <glgame2d/OpenGL.hpp>
#include <glgame2d/Renderer.hpp>
#include <glgame2d/Texture.hpp>
#include <glgame2d/Tilemap.hpp>
#include <glgame2d/Window.hpp>


// Fixtures in assets/tilemap: a 4x2 map of 8x8 tiles using two tilesets,
// tiles.tsj (two tiles, GIDs 1-2) and props.tsj (one tile, GID 3).
// The ground layer is
//     1 2 0 0
//     1 1 3 0
// so a loaded map has 5 tiles. Every other .tmj breaks exactly one thing.


namespace {


bool contains(const std::string& text, const std::string& part)
{
    return text.find(part) != std::string::npos;
}

// Draws the map and returns the filter mode of the texture left bound on slot 0,
// which is the tileset texture of the last tile drawn.
GLint lastDrawnTilesetFilter(const glgame2d::Tilemap& tilemap, const glgame2d::Window& window)
{
    glgame2d::Renderer renderer{};
    glgame2d::Camera camera{ glm::vec2{ 640.0f, 480.0f } };
    renderer.beginScene(camera.getViewProjectionMatrix());
    tilemap.render(renderer);

    GLint textureID = 0;
    GLint filter = 0;
    GLCall( glActiveTexture(GL_TEXTURE0) );
    GLCall( glGetIntegerv(GL_TEXTURE_BINDING_2D, &textureID) );
    REQUIRE(textureID != 0);
    GLCall( glGetTexParameteriv(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, &filter) );
    return filter;
}


} // namespace


TEST_CASE("Valid tilemap loads", "[Tilemap]")
{
    glgame2d::Window window = makeWindow();

    LogCapture capture{};
    glgame2d::Tilemap tilemap{ "assets/tilemap/valid.tmj" };

    REQUIRE(tilemap.isLoaded());
    REQUIRE(contains(capture.str(), "Successfully loaded tilemap"));

    const auto& rects = tilemap.getRects();
    REQUIRE(rects.size() == 5);

    // Second row, third column: the prop tile (GID 3) from the second tileset.
    // Positions are y-down pixels: column 2 * 8 = 16, row 1 * 8 = 8.
    const auto it = rects.find(glgame2d::Tilemap::Position{ 16, 8 });
    REQUIRE(it != rects.end());
    REQUIRE(it->second.w == 8);
    REQUIRE(it->second.h == 8);
}

TEST_CASE("Tilemap failures are reported by isLoaded", "[Tilemap]")
{
    glgame2d::Window window = makeWindow();

    SECTION("Map file does not exist")
    {
        LogCapture capture{};
        glgame2d::Tilemap tilemap{ "assets/tilemap/does_not_exist.tmj" };
        REQUIRE_FALSE(tilemap.isLoaded());
        REQUIRE(contains(capture.str(), "Failed to open tilemap file"));
    }

    SECTION("Map file is invalid JSON")
    {
        LogCapture capture{};
        glgame2d::Tilemap tilemap{ "assets/tilemap/invalid.tmj" };
        REQUIRE_FALSE(tilemap.isLoaded());
        REQUIRE(contains(capture.str(), "Failed to parse tilemap"));
    }

    SECTION("Map is missing a required key")
    {
        LogCapture capture{};
        glgame2d::Tilemap tilemap{ "assets/tilemap/missing_key.tmj" };
        REQUIRE_FALSE(tilemap.isLoaded());
        REQUIRE(contains(capture.str(), "'width'"));
    }

    SECTION("One of two tileset files does not exist")
    {
        LogCapture capture{};
        glgame2d::Tilemap tilemap{ "assets/tilemap/missing_tileset.tmj" };
        REQUIRE_FALSE(tilemap.isLoaded());
        REQUIRE(contains(capture.str(), "Failed to load tileset info"));
    }

    SECTION("The only tileset file does not exist")
    {
        // Used to leave no tilesets at all and assert in getTilesetByGID.
        LogCapture capture{};
        glgame2d::Tilemap tilemap{ "assets/tilemap/only_tileset_missing.tmj" };
        REQUIRE_FALSE(tilemap.isLoaded());
        REQUIRE(tilemap.getRects().size() == 5);
    }

    SECTION("Tileset file is invalid JSON")
    {
        LogCapture capture{};
        glgame2d::Tilemap tilemap{ "assets/tilemap/invalid_tileset.tmj" };
        REQUIRE_FALSE(tilemap.isLoaded());
        REQUIRE(contains(capture.str(), "Failed to parse tilemap"));
    }

    SECTION("Tileset image does not exist")
    {
        LogCapture capture{};
        glgame2d::Tilemap tilemap{ "assets/tilemap/missing_image.tmj" };
        REQUIRE_FALSE(tilemap.isLoaded());
        REQUIRE(contains(capture.str(), "Failed to load tileset image"));
    }

    SECTION("Tileset image is not a valid image")
    {
        LogCapture capture{};
        glgame2d::Tilemap tilemap{ "assets/tilemap/corrupt_image.tmj" };
        REQUIRE_FALSE(tilemap.isLoaded());
        REQUIRE(contains(capture.str(), "Failed to load tileset image"));
    }
}

TEST_CASE("Tilemap passes its texture config to the tilesets", "[Tilemap]")
{
    glgame2d::Window window = makeWindow();

    SECTION("Default config")
    {
        glgame2d::Tilemap tilemap{ "assets/tilemap/valid.tmj" };
        REQUIRE(tilemap.isLoaded());
        REQUIRE(lastDrawnTilesetFilter(tilemap, window) == GL_LINEAR);
    }

    SECTION("Nearest filtering")
    {
        glgame2d::TextureConfig config{ .filterMode = glgame2d::FilterMode::Nearest };
        glgame2d::Tilemap tilemap{ "assets/tilemap/valid.tmj", config };
        REQUIRE(tilemap.isLoaded());
        REQUIRE(lastDrawnTilesetFilter(tilemap, window) == GL_NEAREST);
    }
}
