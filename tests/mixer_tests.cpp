#include <catch2/catch_test_macros.hpp>

#include <type_traits>

#include <glgame2d/Mixer.hpp>
#include <utility>

TEST_CASE("Mixer is not copyable", "[Mixer]")
{
    static_assert(!std::is_copy_constructible_v<glgame2d::Mixer>);
    static_assert(!std::is_copy_assignable_v<glgame2d::Mixer>);
}

TEST_CASE("Sound can be destroyed before its Mixer", "[Mixer]")
{
    glgame2d::Mixer mixer;
    REQUIRE(mixer.isLoaded());

    {
        glgame2d::Sound sound = mixer.load("assets/beep.wav");
        REQUIRE(sound.isLoaded());
        mixer.play(sound);
    }
}

TEST_CASE("Missing sound file does not cause crash", "[Mixer]")
{
    glgame2d::Mixer mixer;
    REQUIRE(mixer.isLoaded());

    glgame2d::Sound missing = mixer.load("missing.wav");
    REQUIRE(!missing.isLoaded());

    missing.setVolume(1.5f);
    missing.setLooping();
    mixer.play(missing);
}

TEST_CASE("Sound semantics", "[Mixer]")
{
    glgame2d::Mixer mixer;
    REQUIRE(mixer.isLoaded());
    
    glgame2d::Sound source = mixer.load("assets/beep.wav");
    REQUIRE(source.isLoaded());

    SECTION("Move constructor")
    {
        glgame2d::Sound destination{ std::move(source) };
        REQUIRE(!source.isLoaded());
        REQUIRE(destination.isLoaded());
    }

    SECTION("Move assignment operator")
    {
        glgame2d::Sound destination = mixer.load("assets/beep.wav");
        destination = std::move(source);
        REQUIRE(!source.isLoaded());
        REQUIRE(destination.isLoaded());
    }
}
