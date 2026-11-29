#include "glgame2d/Font.hpp"

#include <cassert>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <vector>

#include "glgame2d/Texture.hpp"
#include "glgame2d/ensureContextOrAbort.hpp"
#include "glgame2d/logging.hpp"


namespace glgame2d {


Font::Font(const std::filesystem::path& fontFilePath, float fontSize)
    : m_FontFilePath{ fontFilePath }, m_LineHeight{ 0.0f }, m_FontSize{ fontSize },
    m_PackedChars{}, m_AlignedQuads{},
    m_FontTexture{}
{
    ensureContextOrAbort();

    std::vector<uint8_t> fontTextureData = setupFont(m_FontFilePath);
    if (fontTextureData.empty()) {
        logging::error("[Font] Failed to load font '{}'", m_FontFilePath.string());
        m_FontTexture = Texture::makePlaceholder();
    }
    else {
        logging::info("[Font] Loaded font texture from '{}'", m_FontFilePath.string());
        setupFontTexture(fontTextureData);
    }
}

unsigned int Font::textureID() const
{
    return m_FontTexture.textureID();
}

bool Font::isLoaded() const
{
    return m_FontTexture.isLoaded();
}

std::vector<uint8_t> Font::setupFont(const std::filesystem::path& fontFile)
{
    if (!std::filesystem::is_regular_file(fontFile)) {
        return std::vector<uint8_t>{};
    }

    // Read the font file
    std::ifstream inputStream(fontFile, std::ios::binary);
    if (!inputStream.is_open()) {
        return std::vector<uint8_t>{};
    }

    inputStream.seekg(0, std::ios::end);
    std::streampos fontFileSize = inputStream.tellg();
    inputStream.seekg(0, std::ios::beg);

    if (fontFileSize <= 0) {
        return std::vector<uint8_t>{};
    }

    std::vector<uint8_t> fontDataBuf;
    fontDataBuf.resize(fontFileSize);
    inputStream.read(reinterpret_cast<char*>(fontDataBuf.data()), fontFileSize);

    stbtt_fontinfo fontInfo = {};

    if (!stbtt_InitFont(&fontInfo, fontDataBuf.data(), 0)) {
        logging::error("[Font] stbtt_InitFont() Failed!");
        return std::vector<uint8_t>{};
    }

    int ascent = 0, descent = 0, lineGap = 0;
    stbtt_GetFontVMetrics(&fontInfo, &ascent, &descent, &lineGap);
    m_LineHeight = (ascent - descent + lineGap) * stbtt_ScaleForPixelHeight(&fontInfo, m_FontSize);
    
    uint32_t fontCount = stbtt_GetNumberOfFonts(fontDataBuf.data());
    logging::info("[Font] Font File: {} has {} fonts", fontFile.string(), fontCount);

    std::vector<uint8_t> fontAtlasTextureData;
    fontAtlasTextureData.resize(fontAtlasWidth * fontAtlasHeight);

    stbtt_pack_context ctx;

    stbtt_PackBegin(
        &ctx,                                   // stbtt_pack_context (this call will initialize it) 
        fontAtlasTextureData.data(),            // Font Atlas texture data
        fontAtlasWidth,                         // Width of the font atlas texture
        fontAtlasHeight,                        // Height of the font atlas texture
        0,                                      // Stride in bytes
        1,                                      // Padding between the glyphs
        nullptr);
    int packSuccess = stbtt_PackFontRange(
        &ctx,                                   // stbtt_pack_context
        fontDataBuf.data(),                     // Font Atlas texture data
        0,                                      // Font Index                                 
        m_FontSize,                             // Size of font in pixels. (Use STBTT_POINT_SIZE(m_FontSize) to use points) 
        codePointOfFirstChar,                   // Code point of the first charecter
        charsToIncludeInFontAtlas,              // No. of characters to be included in the font atlas 
        m_PackedChars                           // stbtt_packedchar array, this struct will contain the data to render a glyph
    );
    stbtt_PackEnd(&ctx);
    
    if (packSuccess == 0)
    {
        logging::error("[Font] Glyphs do not fit in 512x512 atlas at size {} for '{}'", m_FontSize, m_FontFilePath.string());
        return std::vector<uint8_t>{};
    }

    for (int i = 0; i < charsToIncludeInFontAtlas; i++)
    {
        float unusedX, unusedY;

        stbtt_GetPackedQuad(
            m_PackedChars,                      // Array of stbtt_packedchar
            fontAtlasWidth,                     // Width of the font atlas texture
            fontAtlasHeight,                    // Height of the font atlas texture
            i,                                  // Index of the glyph
            &unusedX, &unusedY,                 // Current position of the glyph in screen pixel coordinates, (not required as we have a different corrdinate system)
            &m_AlignedQuads[i],                 // stbtt_alligned_quad struct. (this struct mainly consists of the texture coordinates)
            0                                   // Align X and Y position to a integer (doesn't matter because we are not using 'unusedX' and 'unusedY')
        );
    }

    return fontAtlasTextureData;
}

void Font::setupFontTexture(const std::vector<uint8_t>& fontTextureData)
{
    // If we got to this point, the data should be valid and non-empty
    assert(fontTextureData.size() == fontAtlasWidth * fontAtlasHeight);

    TextureConfig fontTextureConfig{
        FilterMode::Linear,
        WrapMode::ClampToEdge,
    };
    m_FontTexture = Texture{
        Texture::InitFromPixelsParams{
            .width = fontAtlasWidth,
            .height = fontAtlasHeight,
            .pixelData = fontTextureData.data(),
            .dataFormat = DataFormat::RED,
            .internalFormat = InternalFormat::R8,
            .config = fontTextureConfig,
        }
    };
}



} // namespace glgame2d
