#pragma once

#include <filesystem>


namespace glgame2d {


enum class FilterMode {
    Linear,
    Nearest,
};

enum class WrapMode {
    Repeat,
    MirroredRepeat,
    ClampToEdge,
};

struct TextureConfig {
    FilterMode filterMode = FilterMode::Linear;
    WrapMode wrapMode = WrapMode::ClampToEdge;
};

enum class DataFormat {
    RED, RG, RGB, RGBA
};

enum class InternalFormat {
    R8, RG8, RGB8, RGBA8
};

class Texture
{
public:
    struct InitFromPixelsParams {
        int width;
        int height;
        const void* pixelData;
        DataFormat dataFormat;
        InternalFormat internalFormat;
        TextureConfig config;
    };

public:
    // Create a new texture from a file and upload it to the GPU
    explicit Texture(const std::filesystem::path& assetPath, TextureConfig config = {});
    // Create a new texture directly from pixel data and upload it to the GPU
    explicit Texture(InitFromPixelsParams params);
    Texture();
    Texture(Texture&& other) noexcept;
    Texture& operator=(Texture&& other) noexcept;
    ~Texture();

    Texture(const Texture&) = delete;
    Texture& operator=(const Texture&) = delete;

    static Texture makePlaceholder();

    void bind(unsigned int slot = 0) const;
    unsigned int textureID() const;

    // Was the texture was loaded correctly?
    bool isLoaded() const;

    int width() const;
    int height() const;

private:
    static void initFromPixels(Texture& texture, InitFromPixelsParams params);
    static void initAsPlaceholder(Texture& texture);
    static unsigned int toRealDataFormat(DataFormat format);
    static unsigned int toRealInternalFormat(InternalFormat internalFormat);

private:
    unsigned int m_TextureID;
    int m_Width;
    int m_Height;
    bool m_isLoaded;
};


} // namespace glgame2d
