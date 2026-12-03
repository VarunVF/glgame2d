#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>

#include <cstdint>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include "common.hpp"
#include <glgame2d/Camera.hpp>
#include <glgame2d/Renderer.hpp>
#include <glgame2d/Sprite.hpp>
#include <glgame2d/Texture.hpp>
#include <glgame2d/Window.hpp>


// Camera conventions (engine tracker, "Camera", decided 2 Dec):
//  - World units are pixels. +x is right, +y is DOWN.
//  - The camera's position is the world point shown at the centre of the screen.
//  - Zoom k draws everything k times bigger, pivoting on the camera's position.
//  - Screen coordinates (worldToScreen / screenToWorld) are window pixels with
//    (0, 0) at the top-left, y down: the same as GLFW cursor positions.
//
// API these tests expect:
//    Camera();                               // position (0, 0), zoom 1
//    explicit Camera(glm::vec2 viewportSize);
//    void setViewport(glm::vec2 size);
//    void setPosition(glm::vec2 worldPos);   glm::vec2 getPosition() const;
//    void move(float dx, float dy);          // position += (dx, dy)
//    void setZoom(float zoom);               float getZoom() const;
//    glm::mat4 getViewMatrix() const;        // S(zoom) * T(-position)
//    glm::mat4 getProjectionMatrix() const;  // centred ortho, y down
//    glm::mat4 getViewProjectionMatrix() const;
//    glm::vec2 worldToScreen(glm::vec2 world) const;
//    glm::vec2 screenToWorld(glm::vec2 screen) const;


namespace {


constexpr float eps = 1e-3f;

void requireNear(glm::vec2 actual, glm::vec2 expected)
{
    INFO("actual (" << actual.x << ", " << actual.y << "), expected (" << expected.x << ", " << expected.y << ")");
    REQUIRE_THAT(actual.x, Catch::Matchers::WithinAbs(expected.x, eps));
    REQUIRE_THAT(actual.y, Catch::Matchers::WithinAbs(expected.y, eps));
}

// Where a world point ends up in clip space (after the perspective divide).
glm::vec2 toClip(const glgame2d::Camera& camera, glm::vec2 world)
{
    glm::vec4 clip = camera.getViewProjectionMatrix() * glm::vec4(world, 0.0f, 1.0f);
    return glm::vec2(clip) / clip.w;
}

const glm::vec2 viewport{ 800.0f, 600.0f };
const glm::vec2 screenCentre = viewport / 2.0f;


} // namespace


TEST_CASE("Camera state", "[Camera]")
{
    glgame2d::Camera camera{ viewport };

    SECTION("Default camera is at the origin with zoom 1 and an identity view")
    {
        requireNear(camera.getPosition(), { 0.0f, 0.0f });
        REQUIRE(camera.getZoom() == 1.0f);
        REQUIRE(camera.getViewMatrix() == glm::mat4(1.0f));
    }

    SECTION("move() changes the position, and the view is its negative")
    {
        camera.move(23.0f, 19.0f);
        requireNear(camera.getPosition(), { 23.0f, 19.0f });

        // Note, the view is the negative of the camera.
        glm::mat4 expected = glm::translate(glm::mat4(1.0f), glm::vec3(-23.0f, -19.0f, 0.0f));
        REQUIRE(camera.getViewMatrix() == expected);
    }

    SECTION("move() is relative to the current position")
    {
        camera.setPosition({ 100.0f, 50.0f });
        camera.move(10.0f, -5.0f);
        requireNear(camera.getPosition(), { 110.0f, 45.0f });
    }

    SECTION("setZoom takes effect immediately")
    {
        // Old bug: setScale only stored the value; the view changed on the next ease.
        camera.setZoom(0.5f);
        REQUIRE(camera.getViewMatrix() != glm::mat4(1.0f));
        REQUIRE(camera.getZoom() == 0.5f);
    }

    SECTION("Nothing overrides the position: zoom and moves after setPosition keep it")
    {
        // Old bug: move() edited the view matrix and the next rebuild threw it away.
        camera.setPosition({ 300.0f, 200.0f });
        camera.setZoom(2.0f);
        requireNear(camera.getPosition(), { 300.0f, 200.0f });
        requireNear(camera.worldToScreen({ 300.0f, 200.0f }), screenCentre);

        camera.move(10.0f, 0.0f);
        camera.setZoom(3.0f);
        requireNear(camera.getPosition(), { 310.0f, 200.0f });
        requireNear(camera.worldToScreen({ 310.0f, 200.0f }), screenCentre);
    }

    SECTION("The view matrix is invertible (z scale is not 0)")
    {
        camera.setZoom(2.0f);
        REQUIRE(glm::determinant(camera.getViewMatrix()) != 0.0f);
    }
}


TEST_CASE("Camera centres its position at every zoom", "[Camera]")
{
    // This is the zoom bug from the new game (tracker C1):
    // at zoom != 1, the target drifted off-centre by (zoom - 1) * its distance from the world origin.
    glgame2d::Camera camera{ viewport };
    const glm::vec2 player{ 1234.0f, -567.0f };   // far from the origin on purpose
    camera.setPosition(player);

    for (float zoom : { 1.0f, 2.0f, 0.5f, 3.7f }) {
        CAPTURE(zoom);
        camera.setZoom(zoom);

        requireNear(toClip(camera, player), { 0.0f, 0.0f });
        requireNear(camera.worldToScreen(player), screenCentre);
    }
}


TEST_CASE("Camera projection: pixels, y down", "[Camera]")
{
    glgame2d::Camera camera{ viewport };
    const glm::vec2 pos{ 500.0f, 400.0f };
    camera.setPosition(pos);

    SECTION("At zoom 1, one world pixel is one screen pixel")
    {
        requireNear(camera.worldToScreen(pos + glm::vec2{ 100.0f, 0.0f }), screenCentre + glm::vec2{ 100.0f, 0.0f });
        requireNear(camera.worldToScreen(pos + glm::vec2{ 0.0f, 50.0f }), screenCentre + glm::vec2{ 0.0f, 50.0f });
    }

    SECTION("World +y is down the screen")
    {
        // In clip space +y is up, so a point below the camera must have negative clip y.
        REQUIRE(toClip(camera, pos + glm::vec2{ 0.0f, 100.0f }).y < 0.0f);
        REQUIRE(camera.worldToScreen(pos + glm::vec2{ 0.0f, 100.0f }).y > screenCentre.y);
    }

    SECTION("At zoom 1 the screen corners are half a viewport from the camera")
    {
        requireNear(toClip(camera, pos - viewport / 2.0f), { -1.0f,  1.0f });   // top-left
        requireNear(toClip(camera, pos + viewport / 2.0f), {  1.0f, -1.0f });   // bottom-right
    }

    SECTION("Zoom pivots on the camera: distances from it scale by the zoom")
    {
        camera.setZoom(2.0f);
        requireNear(camera.worldToScreen(pos + glm::vec2{ 100.0f, 0.0f }), screenCentre + glm::vec2{ 200.0f, 0.0f });
        requireNear(camera.worldToScreen(pos + glm::vec2{ 0.0f, 50.0f }), screenCentre + glm::vec2{ 0.0f, 100.0f });

        camera.setZoom(0.5f);
        requireNear(camera.worldToScreen(pos + glm::vec2{ 100.0f, 0.0f }), screenCentre + glm::vec2{ 50.0f, 0.0f });
    }
}


TEST_CASE("Camera screen <-> world conversion", "[Camera]")
{
    glgame2d::Camera camera{ viewport };
    camera.setPosition({ -321.0f, 987.0f });
    camera.setZoom(2.5f);

    SECTION("The screen centre is the camera position")
    {
        requireNear(camera.screenToWorld(screenCentre), camera.getPosition());
    }

    SECTION("The top-left screen pixel is half a viewport / zoom up-left of the camera")
    {
        requireNear(camera.screenToWorld({ 0.0f, 0.0f }), camera.getPosition() - viewport / 2.0f / 2.5f);
    }

    SECTION("worldToScreen and screenToWorld round-trip")
    {
        for (glm::vec2 world : { glm::vec2{ 0.0f, 0.0f }, glm::vec2{ -321.0f, 987.0f }, glm::vec2{ 17.5f, -42.25f }, glm::vec2{ 1000.0f, 1000.0f } }) {
            requireNear(camera.screenToWorld(camera.worldToScreen(world)), world);
        }
        for (glm::vec2 screen : { glm::vec2{ 0.0f, 0.0f }, screenCentre, glm::vec2{ 799.0f, 599.0f }, glm::vec2{ 12.0f, 345.0f } }) {
            requireNear(camera.worldToScreen(camera.screenToWorld(screen)), screen);
        }
    }
}


TEST_CASE("Camera viewport", "[Camera]")
{
    glgame2d::Camera camera{ viewport };
    camera.setPosition({ 100.0f, 100.0f });
    camera.setZoom(2.0f);

    SECTION("After a resize, the position is still at the new centre")
    {
        const glm::vec2 resized{ 1280.0f, 720.0f };
        camera.setViewport(resized);

        requireNear(toClip(camera, { 100.0f, 100.0f }), { 0.0f, 0.0f });
        requireNear(camera.worldToScreen({ 100.0f, 100.0f }), resized / 2.0f);
    }

    SECTION("A resize shows more of the world instead of stretching it")
    {
        // 100 world px at zoom 2 is 200 screen px, whatever the window size.
        camera.setViewport({ 1280.0f, 720.0f });
        requireNear(camera.worldToScreen({ 200.0f, 100.0f }), glm::vec2{ 640.0f, 360.0f } + glm::vec2{ 200.0f, 0.0f });
    }
}


TEST_CASE("HUD camera: world pixels are screen pixels", "[Camera]")
{
    // A HUD camera looks at the middle of the viewport, so world (0, 0) is the top-left of the screen.
    glgame2d::Camera hud{ viewport };
    hud.setPosition(viewport / 2.0f);

    for (glm::vec2 p : { glm::vec2{ 0.0f, 0.0f }, glm::vec2{ 10.0f, 20.0f }, glm::vec2{ 799.0f, 599.0f } }) {
        requireNear(hud.worldToScreen(p), p);
    }
    requireNear(toClip(hud, { 0.0f, 0.0f }), { -1.0f, 1.0f });
}


// Readback: checks the whole draw path (camera + renderer + model matrix), not just the camera maths.
// Adjust the two renderer calls if your new Renderer API differs; what's asserted is the point.
TEST_CASE("Sprite under the camera is drawn centred and scaled by the zoom", "[Camera][Renderer]")
{
    glgame2d::Window window = makeWindow(640, 480);
    glgame2d::Renderer renderer{};

    const uint8_t white[4] = { 255, 255, 255, 255 };
    glgame2d::Texture texture{ glgame2d::Texture::InitFromPixelsParams{
        1, 1, white, glgame2d::DataFormat::RGBA, glgame2d::InternalFormat::RGBA8,
        { glgame2d::FilterMode::Nearest, glgame2d::WrapMode::ClampToEdge } } };

    // 16x16 sprite whose centre is the camera position, far from the origin.
    const glm::vec2 centre{ 1000.0f, 2000.0f };
    glgame2d::Sprite sprite{ centre - glm::vec2{ 8.0f, 8.0f }, { 16.0f, 16.0f }, &texture };

    auto [fbWidth, fbHeight] = window.getFramebufferSize();
    glgame2d::Camera camera{ glm::vec2{ 640.0f, 480.0f } };
    camera.setPosition(centre);

    for (float zoom : { 1.0f, 2.0f }) {
        CAPTURE(zoom);
        camera.setZoom(zoom);

        renderer.clear();
        renderer.beginScene(camera.getViewProjectionMatrix());
        renderer.drawSprite(sprite);

        auto box = litBoundingBox(window);
        REQUIRE(box.has_value());

        // The window may have a different framebuffer size on HiDPI; compare in framebuffer pixels.
        const float pxPerUnit = fbWidth / 640.0f;
        const float expectedSize = 16.0f * zoom * pxPerUnit;

        REQUIRE_THAT(box->centerX(), Catch::Matchers::WithinAbs(fbWidth / 2.0f, 1.0));
        REQUIRE_THAT(box->centerY(), Catch::Matchers::WithinAbs(fbHeight / 2.0f, 1.0));
        REQUIRE_THAT(static_cast<float>(box->width()), Catch::Matchers::WithinAbs(expectedSize, 1.0));
        REQUIRE_THAT(static_cast<float>(box->height()), Catch::Matchers::WithinAbs(expectedSize, 1.0));
    }

    SECTION("A sprite below the camera in the world is drawn below the centre")
    {
        camera.setZoom(1.0f);
        sprite.position.y += 100.0f;

        renderer.clear();
        renderer.beginScene(camera.getViewProjectionMatrix());
        renderer.drawSprite(sprite);

        auto box = litBoundingBox(window);
        REQUIRE(box.has_value());
        REQUIRE(box->centerY() > fbHeight / 2.0f);
    }
}
