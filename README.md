# glgame2d

## Conventions

The sign convention generally used is to take rightwards and downwards as positive, which matches standard 2D computer graphics conventions.
- World units are pixels. +x is right, +y is down.
- The position of a Sprite is taken from its top-left corner, and its size extends right and down from that point. The same convention is used for Rect.
- The position of a camera is the world point that is to be placed at the screen's centre.
- For camera zooming, a zoom factor more than 1.0 zooms in (everything gets larger), while a zoom factor less than 1.0 zooms out.
- Screen coordinates (such as in `worldToScreen`, the mouse) are window pixels. (0, 0) is at the top-left, and y grows downwards.
- Screen coordinates extend to the window size, not the framebuffer size.
- A `uvRect` is (u0, v0, u1, v1), where (u0, v0) is the top-left and (u1, v1) is the bottom-right of the texture. v = 0 is the image's top row (images aren't flipped on load).
- Physics: gravity is also positive downwards. So an upwards jump for example should use a negative y velocity.
- Tilemap loading: Tiled maps are used as is, since Tiled also uses y-down convention.
- Tilemap collision layers: every tile in a tile layer is solid. Tile objects in an object layer are drawn but not solid.
- Gamepad axis values for both joysticks are in the range [-1, 1], increasing rightwards and downwards.
- Gamepad axis values for both triggers are in the range [0, 1], increasing the further down the trigger is pressed.

## Installation

This project requires C++23. It uses the CMake build system.
Clone the repository, configure and build.

```sh
git clone https://github.com/VarunVF/glgame2d.git
cd glgame2d/
mkdir build/ && cd build/
cmake ..
cmake --build .
```

When compiling on Linux, ensure that dependencies for Wayland and X11 are installed.
For example, on Debian and derivatives like Ubuntu:

```sh
sudo apt install libwayland-dev libxkbcommon-dev xorg-dev
```

## Running Tests

Run `ctest` from the repo root:
```bash
ctest --test-dir build/
```

## Tilemaps

glgame2d can load and render tilemaps made with [Tiled Map Editor](https://www.mapeditor.org/) through the `Tilemap` class.
Export tilemaps and tilesets in JSON format (`.tmj` / `.tsj`).

## Third-Party Libraries

- [glad](https://github.com/Dav1dde/glad)
- [GLFW](https://github.com/glfw/glfw)
- [GLM](https://github.com/g-truc/glm)
- [JSON for Modern C++](https://github.com/nlohmann/json)
- [miniaudio](https://github.com/mackron/miniaudio)
- [stb_image / stb_truetype](https://github.com/nothings/stb)

Font rendering is adapted from [stb-truetype-example](https://github.com/shreyaspranav/stb-truetype-example). Tests use [Catch2](https://github.com/catchorg/Catch2).

See [THIRD_PARTY_LICENSES.md](THIRD_PARTY_LICENSES.md) for full license texts.
