#include <catch2/catch_test_macros.hpp>

#include <glgame2d/Sprite.hpp>


TEST_CASE("Intersecting Sprites with the same size must collide", "[Sprite]")
{
    glgame2d::Sprite sprite1 {
        glm::vec2{ 0.0f, 0.0f },
        glm::vec2{ 16.0f, 16.0f }
    };
    glgame2d::Sprite sprite2 {
        glm::vec2{ 5.0f, 0.0f },
        glm::vec2{ 16.0f, 16.0f }
    };

    REQUIRE(sprite1.collides(sprite2));
}

TEST_CASE("Intersecting Sprites with different sizes must collide", "[Sprite]")
{
    glgame2d::Sprite sprite1 {
        glm::vec2{  0.0f,  0.0f },
        glm::vec2{ 32.0f, 32.0f }
    };
    glgame2d::Sprite sprite2 {
        glm::vec2{  0.0f, 20.0f },
        glm::vec2{ 32.0f,  4.0f }
    };

    REQUIRE(sprite1.collides(sprite2));
}

TEST_CASE("Non-intersecting Sprites must not collide", "[Sprite]")
{
    glgame2d::Sprite sprite1 {
        glm::vec2{ 0.0f, 0.0f },
        glm::vec2{ 16.0f, 16.0f }
    };
    glgame2d::Sprite sprite2 {
        glm::vec2{ 32.0f, 0.0f },
        glm::vec2{ 16.0f, 16.0f }
    };

    REQUIRE_FALSE(sprite1.collides(sprite2));
}

TEST_CASE("Sprites that only share an edge must not collide", "[Sprite]")
{
    glgame2d::Sprite sprite1 {
        glm::vec2{ 0.0f, 0.0f },
        glm::vec2{ 16.0f, 16.0f }
    };
    glgame2d::Sprite sprite2 {
        glm::vec2{ 16.0f, 0.0f },
        glm::vec2{ 16.0f, 16.0f }
    };

    REQUIRE_FALSE(sprite1.collides(sprite2));

    glgame2d::Sprite sprite3 {
        glm::vec2{ 15.9f, 0.0f },
        glm::vec2{ 16.0f, 16.0f }
    };
    REQUIRE(sprite1.collides(sprite3));
}
