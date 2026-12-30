# glgame2d

![CI Workflow](https://github.com/VarunVF/glgame2d/actions/workflows/build.yml/badge.svg)

A 2D game framework in C++23, built on OpenGL 3.3 (desktop) and WebGL 2 (web).
Supports Windows, Linux, and web via emscripten (experimental).

This project is meant for game jams and small games. Features are added based on what games need.
For big or complex projects, use a modern game engine.

![glgame2d demo](docs/demo.gif)

## Example

Below is a minimal example. You can find more in [`examples/`](examples).

```cpp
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
```

## Features

- `Camera`: 2D camera with position, zoom, and world/screen conversion of coordinates.
- `Clock`: game loop timing.
- `Entity`: platformer body with gravity, tile collision, and contact queries (`isOnFloor`, `isOnCeiling`, ...).
- `Font` / `FontRenderer`: TrueType fonts via stb_truetype (ASCII).
- `Game` / `run`: main loop with fixed timestep updates, variable updates, and drawing.
- `Input`: query input from keyboard, mouse, and gamepad.
- `logging`: info/warn/error with a swappable output sink (main thread).
- `Mixer`: plays sounds via miniaudio.
- `Texture`: load GPU textures from files or from raw pixel data with custom filter and wrap settings.
- `Tilemap`: load and render tilemaps made with [Tiled Map Editor](https://www.mapeditor.org/). Tile-layer collision is supported. Export tilemaps and tilesets in JSON format (`.tmj` / `.tsj`).
- `Window`: GLFW window, supports icon and size queries.

## Conventions

- World units are pixels. +x is right, +y is down.
- The position of a Sprite is taken from its top-left corner, and its size extends right and down from that point. The same convention is used for Rect.
- The position of a camera is the world point that is to be placed at the screen's centre.
- For camera zooming, a zoom factor more than 1.0 zooms in (everything gets larger), while a zoom factor less than 1.0 zooms out.
- Screen coordinates (such as in `worldToScreen`, the mouse) are window pixels. (0, 0) is at the top-left, and y grows downwards.
- Screen coordinates extend to the window size, not the framebuffer size, because these values differ on HiDPI.
- A `Rect` with position (x, y) and size (w, h) spans from its top-left corner (x, y) to its bottom-right corner (x+w, y+h). Two `Rect`s with touching edges do not overlap.
- A `uvRect` is (u0, v0, u1, v1), where (u0, v0) is the top-left and (u1, v1) is the bottom-right of the texture. v = 0 is the image's top row (images aren't flipped on load).
- Physics: gravity is also positive downwards. So an upwards jump for example should use a negative y velocity.
- Tilemap loading: Tiled maps are used as is, since Tiled also uses y-down convention.
- Tilemap collision layers: every tile in a tile layer is solid. Tile objects in an object layer are drawn but not solid.
- Gamepad axis values for both joysticks are in the range [-1, 1], increasing rightwards and downwards.
- Gamepad axis values for both triggers are in the range [0, 1], increasing the further down the trigger is pressed.

## Installation

This project requires C++23 (GCC 14+, Clang 18+ or MSVC 17.7+). It uses the CMake build system.
Clone the repository, configure and build.

```sh
git clone https://github.com/VarunVF/glgame2d.git
cd glgame2d/
mkdir build/ && cd build/
cmake ..
cmake --build . --parallel 8
```

To skip building the tests, pass `-DGLGAME2D_BUILD_TESTS=OFF` when configuring.

When compiling on Linux, ensure that dependencies for Wayland and X11 are installed.
For example, on Debian and derivatives like Ubuntu:

```sh
sudo apt install libwayland-dev libxkbcommon-dev xorg-dev
```

To try the examples, run them from the `examples/` folder.
```sh
cd examples && ../build/examples/game
```

## Running Tests

Unit tests and rendering tests use Catch2.
There are also pixel readbacks to check what is drawn.

Run `ctest` from the repo root:
```bash
ctest --test-dir build/ --output-on-failure
```

For debugging, pass `-DGLGAME2D_SANITIZE=ON` to CMake to build with ASan and UBSan.


## Third-Party Libraries

- [glad](https://github.com/Dav1dde/glad)
- [GLFW](https://github.com/glfw/glfw)
- [GLM](https://github.com/g-truc/glm)
- [JSON for Modern C++](https://github.com/nlohmann/json)
- [miniaudio](https://github.com/mackron/miniaudio)
- [stb_image / stb_truetype](https://github.com/nothings/stb)

Font rendering is adapted from [stb-truetype-example](https://github.com/shreyaspranav/stb-truetype-example). Tests use [Catch2](https://github.com/catchorg/Catch2).

See [THIRD_PARTY_LICENSES.md](THIRD_PARTY_LICENSES.md) and [examples/THIRD_PARTY_LICENSES.md](examples/THIRD_PARTY_LICENSES.md) for full license texts.

## License

[MIT License](LICENSE)
