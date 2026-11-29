#include <catch2/catch_test_macros.hpp>

#include <cstdint>
#include <vector>

#include "common.hpp"
#include <glgame2d/GLCall.hpp>
#include <glgame2d/OpenGL.hpp>
#include <glgame2d/Texture.hpp>
#include <glgame2d/Window.hpp>


namespace {


// Reads level 0 of the texture back from the GPU, tightly packed.
// Desktop only: glGetTexImage does not exist in GLES3/WebGL2.
std::vector<uint8_t> readTexture(const glgame2d::Texture& texture, GLenum format, int bytesPerPixel)
{
    texture.bind();

    GLint width = 0, height = 0;
    GLCall( glGetTexLevelParameteriv(GL_TEXTURE_2D, 0, GL_TEXTURE_WIDTH, &width) );
    GLCall( glGetTexLevelParameteriv(GL_TEXTURE_2D, 0, GL_TEXTURE_HEIGHT, &height) );

    std::vector<uint8_t> pixels(static_cast<size_t>(width) * height * bytesPerPixel);

    // Without this, GL pads each row it writes to a multiple of 4 bytes,
    // and odd-width readbacks would look skewed even when the upload was right.
    GLint oldAlignment = 0;
    GLCall( glGetIntegerv(GL_PACK_ALIGNMENT, &oldAlignment) );
    GLCall( glPixelStorei(GL_PACK_ALIGNMENT, 1) );
    GLCall( glGetTexImage(GL_TEXTURE_2D, 0, format, GL_UNSIGNED_BYTE, pixels.data()) );
    GLCall( glPixelStorei(GL_PACK_ALIGNMENT, oldAlignment) );

    return pixels;
}

GLint textureWidth(const glgame2d::Texture& texture)
{
    texture.bind();
    GLint width = 0;
    GLCall( glGetTexLevelParameteriv(GL_TEXTURE_2D, 0, GL_TEXTURE_WIDTH, &width) );
    return width;
}


} // namespace


TEST_CASE("Texture formats from image files", "[Texture]")
{
    glgame2d::Window window = makeWindow();

    SECTION("Grayscale image reads back as gray, not red")
    {
        // assets/greyscale.png is 33x33, 8-bit, 1 channel.
        glgame2d::Texture texture{ "assets/greyscale.png" };
        REQUIRE(textureWidth(texture) == 33);   // not the 2x2 placeholder

        std::vector<uint8_t> pixels = readTexture(texture, GL_RGBA, 4);

        // An R8 upload samples as (r, 0, 0, 1), so g and b would be 0.
        size_t nonGrayPixels = 0;
        for (size_t i = 0; i < pixels.size(); i += 4) {
            bool gray = pixels[i] == pixels[i + 1]
                && pixels[i] == pixels[i + 2]
                && pixels[i + 3] == 255;
            nonGrayPixels += !gray;
        }
        REQUIRE(nonGrayPixels == 0);
    }

    SECTION("RGB image is opaque after loading")
    {
        // container.jpg has 3 channels. If the loader's pixel format does not
        // match what stbi_load returned, the alpha bytes come from neighbouring
        // pixels (and past the end of the buffer) instead of being 255.
        glgame2d::Texture texture{ "assets/container.jpg" };
        REQUIRE(textureWidth(texture) == 512);

        std::vector<uint8_t> pixels = readTexture(texture, GL_RGBA, 4);

        size_t nonOpaquePixels = 0;
        for (size_t i = 3; i < pixels.size(); i += 4)
            nonOpaquePixels += pixels[i] != 255;
        REQUIRE(nonOpaquePixels == 0);
    }
}

TEST_CASE("Texture rows from raw pixels", "[Texture]")
{
    glgame2d::Window window = makeWindow();

    // Each case uses a width whose row size is not a multiple of 4 bytes.
    // With the default GL_UNPACK_ALIGNMENT of 4, GL would start each row at the
    // next multiple of 4, so row 2 would begin too late and the image would skew.
    // The source arrays are padded so that a broken upload reads defined memory.

    SECTION("R8, 3x2 (3-byte rows)")
    {
        const uint8_t source[] = {
            1, 2, 3,
            4, 5, 6,
            0, 0,       // padding, not part of the image
        };

        glgame2d::Texture texture{
            glgame2d::Texture::InitFromPixelsParams{
                .width = 3,
                .height = 2,
                .pixelData = source,
                .dataFormat = glgame2d::DataFormat::RED,
                .internalFormat = glgame2d::InternalFormat::R8,
                .config = {},
            }
        };

        std::vector<uint8_t> expected{ 1, 2, 3, 4, 5, 6 };
        REQUIRE(readTexture(texture, GL_RED, 1) == expected);
    }

    SECTION("RGB8, 3x2 (9-byte rows)")
    {
        const uint8_t source[] = {
             1,  2,  3,   4,  5,  6,   7,  8,  9,
            10, 11, 12,  13, 14, 15,  16, 17, 18,
             0,  0,  0,   0,  0,  0,   // padding, not part of the image
        };

        glgame2d::Texture texture{
            glgame2d::Texture::InitFromPixelsParams{
                .width = 3,
                .height = 2,
                .pixelData = source,
                .dataFormat = glgame2d::DataFormat::RGB,
                .internalFormat = glgame2d::InternalFormat::RGB8,
                .config = {},
            }
        };

        std::vector<uint8_t> expected{
             1,  2,  3,   4,  5,  6,   7,  8,  9,
            10, 11, 12,  13, 14, 15,  16, 17, 18,
        };
        REQUIRE(readTexture(texture, GL_RGB, 3) == expected);
    }

    SECTION("Upload leaves GL_UNPACK_ALIGNMENT as it was")
    {
        GLCall( glPixelStorei(GL_UNPACK_ALIGNMENT, 8) );

        const uint8_t source[] = { 255, 255, 255, 255 };
        glgame2d::Texture texture{
            glgame2d::Texture::InitFromPixelsParams{
                .width = 1,
                .height = 1,
                .pixelData = source,
                .dataFormat = glgame2d::DataFormat::RGBA,
                .internalFormat = glgame2d::InternalFormat::RGBA8,
                .config = {},
            }
        };

        GLint alignment = 0;
        GLCall( glGetIntegerv(GL_UNPACK_ALIGNMENT, &alignment) );
        REQUIRE(alignment == 8);

        GLCall( glPixelStorei(GL_UNPACK_ALIGNMENT, 4) );   // back to GL's default
    }
}
