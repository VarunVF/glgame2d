#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>

#include <glm/glm.hpp>

#include "common.hpp"
#include <glgame2d/Entity.hpp>
#include <glgame2d/Sprite.hpp>
#include <glgame2d/Tilemap.hpp>
#include <glgame2d/Window.hpp>


// World is y-down: +y is down the screen.
//
// assets/tilemap/valid.tmj is a 4x2 map of 8x8 tiles:
//     row 0 (y 0..8):   1 2 0 0
//     row 1 (y 8..16):  1 1 3 0
// so x 16..24 in row 0 is empty, with a solid tile below it, and
// x 0..8 in row 1 is solid with nothing below it.
//
// The entity is 4x4, smaller than the tiles on purpose to test collision code.
//
// Gravity is 0 and movement comes from inputVelocity, so each update moves
// exactly velocity * deltaTime: 60 px/s * 0.1 s = 6 px.


namespace {


constexpr float eps = 1e-4f;
constexpr float noGravity = 0.0f;
constexpr float deltaTime = 0.1f;
const glm::vec2 entitySize{ 4.0f, 4.0f };


} // namespace


TEST_CASE("Entity collides with tiles of a different size", "[Entity][Tilemap]")
{
    glgame2d::Window window = makeWindow();   // Tilemap loads textures, so it needs a GL context
    glgame2d::Tilemap tilemap{ "assets/tilemap/valid.tmj" };
    REQUIRE(tilemap.isLoaded());

    SECTION("Falling onto a tile: the entity's bottom rests on the tile's top")
    {
        // Above the props tile at (16, 8); bottom at y = 6, 2 px above it.
        glgame2d::Entity entity{ glgame2d::Sprite{ { 18.0f, 2.0f }, entitySize }, noGravity };

        entity.update(deltaTime, tilemap, { 0.0f, 60.0f });   // 6 px down: would end at y = 8, inside the tile

        // Bottom (y + h) on the tile's top (8), so y = 8 - 4 = 4.
        REQUIRE_THAT(entity.y(), Catch::Matchers::WithinAbs(4.0f, eps));
        REQUIRE_THAT(entity.x(), Catch::Matchers::WithinAbs(18.0f, eps));
    }

    SECTION("Jumping into a tile from below: the entity's top stops at the tile's bottom")
    {
        // Below the tile at (0, 8), whose bottom is y = 16; entity top at 17, 1 px below it.
        glgame2d::Entity entity{ glgame2d::Sprite{ { 2.0f, 17.0f }, entitySize }, noGravity };

        entity.update(deltaTime, tilemap, { 0.0f, -60.0f });   // 6 px up: would end at y = 11, inside the tile

        // Top (y) at the tile's bottom (8 + 8), so y = 16.
        REQUIRE_THAT(entity.y(), Catch::Matchers::WithinAbs(16.0f, eps));
        REQUIRE_THAT(entity.x(), Catch::Matchers::WithinAbs(2.0f, eps));
    }

    SECTION("Moving sideways into a tile: the entity stops at the tile's side")
    {
        // In the empty cell at (16, 0), moving left into the tile at (8, 0), whose right side is x = 16.
        glgame2d::Entity entity{ glgame2d::Sprite{ { 17.0f, 1.0f }, entitySize }, noGravity };

        entity.update(deltaTime, tilemap, { -60.0f, 0.0f });   // 6 px left: would end at x = 11

        REQUIRE_THAT(entity.x(), Catch::Matchers::WithinAbs(16.0f, eps));
        REQUIRE_THAT(entity.y(), Catch::Matchers::WithinAbs(1.0f, eps));
    }

    SECTION("Moving through empty space is not blocked")
    {
        // Row 0, x 16..32 is empty: moving right 6 px from x = 17 must not collide.
        glgame2d::Entity entity{ glgame2d::Sprite{ { 17.0f, 1.0f }, entitySize }, noGravity };

        entity.update(deltaTime, tilemap, { 60.0f, 0.0f });

        REQUIRE_THAT(entity.x(), Catch::Matchers::WithinAbs(23.0f, eps));
        REQUIRE_THAT(entity.y(), Catch::Matchers::WithinAbs(1.0f, eps));
    }
}
