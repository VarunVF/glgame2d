#include "glgame2d/Texture.hpp"

#include <cassert>
#include <filesystem>
#include <string>

#include <stb_image.h>

#include "glgame2d/ensureContextOrAbort.hpp"
#include "glgame2d/GLCall.hpp"
#include "glgame2d/logging.hpp"
#include "glgame2d/OpenGL.hpp"


namespace glgame2d {


namespace {


struct GlConfig {
    GlConfig(TextureConfig config)
    {
        filterMode = realFilterMode(config.filterMode);
        wrapMode = realWrapMode(config.wrapMode);
    }

    static int realFilterMode(FilterMode filterMode)
    {
        switch (filterMode) {
            case FilterMode::Linear:
                return GL_LINEAR;
            case FilterMode::Nearest:
                return GL_NEAREST;
        }

        logging::warn("[Texture] Unknown filtering mode ({})", static_cast<int>(filterMode));
        assert(false && "Unknown filtering mode");
        return GL_LINEAR;
    }

    static int realWrapMode(WrapMode wrapMode)
    {
        switch (wrapMode) {
            case WrapMode::Repeat:
                return GL_REPEAT;
            case WrapMode::MirroredRepeat:
                return GL_MIRRORED_REPEAT;
            case WrapMode::ClampToEdge:
                return GL_CLAMP_TO_EDGE;
        }

        logging::warn("[Texture] Unknown wrap mode ({})", static_cast<int>(wrapMode));
        assert(false && "Unknown wrap mode");
        return GL_CLAMP_TO_EDGE;
    }

    int filterMode;
    int wrapMode;
};


} // namespace


Texture::Texture(const std::filesystem::path& assetPath, TextureConfig config)
    : m_TextureID{ 0 }, m_Width{ 0 }, m_Height{ 0 }, m_isLoaded{ false }
{
    ensureContextOrAbort();

    // Always request 4 channels: the upload below assumes RGBA. Change both together.
    int width, height, nrChannels;
    std::string assetPathStr = assetPath.string();
    unsigned char *data = stbi_load(assetPathStr.c_str(), &width, &height, &nrChannels, 4);
    if (!data) {
        logging::warn("[Texture] Failed to load texture: '{}'", assetPathStr);
        initAsPlaceholder(*this);
        return;
    }

    // RGBA because stbi_load is asked for 4 channels
    initFromPixels(
        *this,
        InitFromPixelsParams{
            .width = width,
            .height = height,
            .pixelData = data,
            .dataFormat = DataFormat::RGBA,
            .internalFormat = InternalFormat::RGBA8,
            .config = config
        }
    );
    stbi_image_free(data);
    logging::info("[Texture] Loaded '{}', file has {} channel(s)", assetPath.string(), nrChannels);
    m_isLoaded = true;
}

Texture::Texture(Texture::InitFromPixelsParams params)
    : m_TextureID{ 0 }, m_Width{ 0 }, m_Height{ 0 }, m_isLoaded{ false }
{
    ensureContextOrAbort();

    initFromPixels(*this, params);
    m_isLoaded = true;
}

Texture::Texture()
    : m_TextureID{ 0 }, m_Width{ 0 }, m_Height{ 0 }, m_isLoaded{ false }
{
}

Texture::Texture(Texture&& other) noexcept
{
    m_TextureID = other.m_TextureID;
    m_isLoaded = other.m_isLoaded;
    m_Width = other.m_Width;
    m_Height = other.m_Height;

    other.m_TextureID = 0;
    other.m_isLoaded = false;
    other.m_Width = 0;
    other.m_Height = 0;
}

Texture& Texture::operator=(Texture&& other) noexcept
{
    if (this != &other) {
        GLCall( glDeleteTextures(1, &m_TextureID) );

        m_TextureID = other.m_TextureID;
        m_isLoaded = other.m_isLoaded;
        m_Width = other.m_Width;
        m_Height = other.m_Height;

        other.m_TextureID = 0;
        other.m_isLoaded = false;
        other.m_Width = 0;
        other.m_Height = 0;
    }
    
    return *this;
}

Texture::~Texture()
{
    GLCall( glDeleteTextures(1, &m_TextureID) );
}


Texture Texture::makePlaceholder()
{
    Texture texture{};
    initAsPlaceholder(texture);
    return texture;
}

void Texture::bind(unsigned int slot) const
{
    GLCall(glActiveTexture(GL_TEXTURE0 + slot));
    GLCall(glBindTexture(GL_TEXTURE_2D, m_TextureID));
}

unsigned int Texture::textureID() const
{
    return m_TextureID;
}

bool Texture::isLoaded() const
{
    return m_isLoaded;
}

int Texture::width() const
{
    return m_Width;
}

int Texture::height() const
{
    return m_Height;
}

void Texture::initFromPixels(Texture& texture, InitFromPixelsParams params)
{
    ensureContextOrAbort();

    GlConfig realConfig{ params.config };
    GLenum realFormat = toRealDataFormat(params.dataFormat);
    GLenum realInternalFormat = toRealInternalFormat(params.internalFormat);
    
    GLint oldAlignment = 0;
    GLCall(glGetIntegerv(GL_UNPACK_ALIGNMENT, &oldAlignment));
    GLCall(glPixelStorei(GL_UNPACK_ALIGNMENT, 1));

    GLCall(glGenTextures(1, &texture.m_TextureID));
    GLCall(glActiveTexture(GL_TEXTURE0));
    GLCall(glBindTexture(GL_TEXTURE_2D, texture.m_TextureID));
    GLCall(glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, realConfig.wrapMode));
    GLCall(glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, realConfig.wrapMode));
    GLCall(glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, realConfig.filterMode));
    GLCall(glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, realConfig.filterMode));
    GLCall(glTexImage2D(GL_TEXTURE_2D, 0, realInternalFormat, params.width, params.height, 0,
        realFormat, GL_UNSIGNED_BYTE, params.pixelData));
    
    GLCall(glPixelStorei(GL_UNPACK_ALIGNMENT, oldAlignment));

    texture.m_Width = params.width;
    texture.m_Height = params.height;
}

void Texture::initAsPlaceholder(Texture& texture)
{
    // Generate a fallback texture on the fly.
    const unsigned char fallbackData[] = {
        255,   0, 255, 255,  64,   0,  64, 255,
         64,   0,  64, 255, 255,   0, 255, 255
    };
    const int fallbackWidth = 2, fallbackHeight = 2;

    TextureConfig fallbackConfig{
        FilterMode::Nearest,
        WrapMode::Repeat
    };
    initFromPixels(
        texture,
        InitFromPixelsParams{
            .width = fallbackWidth,
            .height = fallbackHeight,
            .pixelData = fallbackData,
            .dataFormat = DataFormat::RGBA,
            .internalFormat = InternalFormat::RGBA8,
            .config = fallbackConfig,
        }
    );
}

unsigned int Texture::toRealDataFormat(DataFormat format)
{
    switch (format) {
        case DataFormat::RED:
            return GL_RED;
        case DataFormat::RG:
            return GL_RG;
        case DataFormat::RGB:
            return GL_RGB;
        case DataFormat::RGBA:
            return GL_RGBA;
    }

    logging::error("[Texture] Unknown data format ({})", static_cast<int>(format));
    assert(false && "Unknown data format");
    return GL_RGBA;
}

unsigned int Texture::toRealInternalFormat(InternalFormat internalFormat)
{
    switch (internalFormat) {
        case InternalFormat::R8:
            return GL_R8;
        case InternalFormat::RG8:
            return GL_RG8;
        case InternalFormat::RGB8:
            return GL_RGB8;
        case InternalFormat::RGBA8:
            return GL_RGBA8;
    }

    logging::error("[Texture] Unknown internal format ({})", static_cast<int>(internalFormat));
    assert(false && "Unknown internal format");
    return GL_RGBA8;
}


} // namespace glgame2d
