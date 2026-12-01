#include "glgame2d/Tilemap.hpp"

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <filesystem>
#include <fstream>
#include <string>
#include <tuple>
#include <utility>
#include <vector>

#include "glgame2d/logging.hpp"
#include "glgame2d/Rect.hpp"
#include "glgame2d/Renderer.hpp"
#include "glgame2d/Sprite.hpp"
#include "glgame2d/Texture.hpp"
#include "glgame2d/Window.hpp"

#include <nlohmann/json.hpp>
#include <glm/glm.hpp>


namespace glgame2d {


Tilemap::Tilemap(const std::filesystem::path& tilemapPath, TextureConfig config)
    : m_MapInfo{},
    m_Tilesets{}, m_TileLayers{}, m_ObjectLayers{},
    m_Rects{}, m_Neighbours{{
        {-1,  1}, {0,  1}, {1,  1},
        {-1,  0}, {0,  0}, {1,  0},
        {-1, -1}, {0, -1}, {1, -1},
    }},
    m_IsLoaded{false}
{
    assert(m_Neighbours.size() == TILES_AROUND_COUNT);

    // Assume the following when loading:
    // - index in root["layers"] array == Z index of that layer

    std::ifstream stream{ tilemapPath };
    if (!stream.is_open())
    {
        logging::error("[Tilemap] Failed to open tilemap file '{}'", tilemapPath.string());
        return;
    }

    bool failed = false;
    try
    {
        nlohmann::json root = nlohmann::json::parse(stream);
        
        loadMapInfo(root);
        if (!loadTilesets(root, tilemapPath, config))
            failed = true;
        loadLayers(root);
        sortTilesetsByGID();
        loadRects();
    }
    catch (const nlohmann::json::exception& e)
    {
        failed = true;
        logging::error("[Tilemap] Failed to parse tilemap '{}': {}", tilemapPath.string(), e.what());
    }

    m_IsLoaded = !failed;
    if (m_IsLoaded)
        logging::info("[Tilemap] Successfully loaded tilemap '{}'", tilemapPath.string());
    else
        logging::error("[Tilemap] Failed to load tilemap from '{}'", tilemapPath.string());
}

void Tilemap::render(const Renderer& renderer, const Window& window) const
{
    for (size_t i = 0; i < m_MapInfo.layerCount; i++)
    {
        const auto& objectLayer = m_ObjectLayers[i];
        for (const auto& object : objectLayer)
        {
            const Tileset& tileset = getTilesetByGID(object.tilegid);
            glm::vec4 uvRect{ computeTileUV(tileset, object.tilegid) };
            glm::vec2 position{
                object.x,
                -(object.y - object.height)
            };
            renderTileFromTileset(renderer, window, tileset, uvRect, position);
        }

        const auto& tileLayer = m_TileLayers[i];
        for (int dataIdx = 0; dataIdx < tileLayer.size(); dataIdx++)
        {
            TileGID gid = tileLayer[dataIdx];
            if (gid == 0) continue; // no tile present

            const auto& tileset = getTilesetByGID(gid);
            glm::vec4 uvRect{ computeTileUV(tileset, gid) };
            glm::vec2 position{
                dataIdx % m_MapInfo.width *  m_MapInfo.tileWidth,
                dataIdx / m_MapInfo.width * -m_MapInfo.tileHeight
            };

            renderTileFromTileset(renderer, window, tileset, uvRect, position);
        }
    }
}

Tilemap::PosList Tilemap::tilesAround(const Rect& rect) const
{
    static_assert(PosList::capacity() == std::tuple_size_v<decltype(m_Neighbours)>);

    PosList tiles{};
    Position tileLoc{
        static_cast<int>(rect.x) / m_MapInfo.tileWidth,
        static_cast<int>(rect.y) / m_MapInfo.tileHeight
    };

    for (const auto& offset : m_Neighbours)
    {
        Position checkLoc = {
            (tileLoc.x + offset.x) * m_MapInfo.tileWidth,
            (tileLoc.y + offset.y) * m_MapInfo.tileHeight
        };

        if (m_Rects.find(checkLoc) != m_Rects.end())
            tiles.push_back(checkLoc);
    }

    return tiles;
}

Tilemap::SpriteList Tilemap::physicsSpritesAround(const Rect& rect) const
{
    static_assert(SpriteList::capacity() == PosList::capacity());

    SpriteList sprites{};
    for (const Position& pos: tilesAround(rect))
    {
        assert(m_Rects.find(pos) != m_Rects.end() &&
            "The position key should exist in the map");

        const Size& size = m_Rects.at(pos);
        sprites.push_back(Sprite{
            glm::vec2{ pos.x, pos.y },
            glm::vec2{ size.w, size.h }
        });
    }

    return sprites;
}

const std::unordered_map<
    Tilemap::Position,
    Tilemap::Size,
    Tilemap::Position::Hasher,
    Tilemap::Position::Equality >&
    glgame2d::Tilemap::getRects() const
{
    return m_Rects;
}

bool Tilemap::isLoaded() const
{
    return m_IsLoaded;
}


void Tilemap::loadMapInfo(const nlohmann::json& root)
{
    m_MapInfo.width = root.at("width");
    m_MapInfo.height = root.at("height");
    m_MapInfo.tileWidth = root.at("tilewidth");
    m_MapInfo.tileHeight = root.at("tileheight");
    m_MapInfo.layerCount = root.at("layers").size();
}

bool Tilemap::loadTilesets(const nlohmann::json& root, const std::filesystem::path& tilemapPath, TextureConfig config)
{
    namespace fs = std::filesystem;

    bool failed = false;
    fs::path parentPath{ tilemapPath.parent_path() };

    for (const auto& tileset : root.at("tilesets"))
    {
        TileGID firstgid = tileset.at("firstgid");
        std::string source = tileset.at("source");
        
        fs::path tilesetInfoPath{ parentPath / source };
        std::ifstream tilesetInfoStream{ tilesetInfoPath };
        if (!tilesetInfoStream.is_open())
        {
            logging::error("[Tilemap] Failed to load tileset info from '{}'", tilesetInfoPath.string());
            // Create a placeholder tileset
            m_Tilesets.emplace_back(
                firstgid,
                Texture::makePlaceholder(),
                1,
                1,
                m_MapInfo.tileWidth,
                m_MapInfo.tileHeight,
                0
            );
            failed = true;
            continue;
        }
        nlohmann::json tilesetInfoJson = nlohmann::json::parse(tilesetInfoStream);

        float tilesetImageHeight = tilesetInfoJson.at("imageheight");
        float tilesetTileHeight = tilesetInfoJson.at("tileheight");

        std::string imagePathStr = tilesetInfoJson.at("image");
        fs::path imagePath = parentPath / imagePathStr;
        Texture texture{ imagePath.lexically_normal(), config };
        if (texture.isLoaded())
        {
            m_Tilesets.emplace_back(
                firstgid,
                std::move(texture),
                tilesetInfoJson.at("columns"),
                static_cast<int>(tilesetImageHeight / tilesetTileHeight),
                tilesetInfoJson.at("imagewidth"),
                tilesetInfoJson.at("imageheight"),
                tilesetInfoJson.at("tilecount")
            );
        }
        else
        {
            // Provide placeholder for missing assets to avoid crashing
            logging::error("[Tilemap] Failed to load tileset image from '{}'", imagePath.string());
            m_Tilesets.emplace_back(
                firstgid,
                Texture::makePlaceholder(),
                tilesetInfoJson.at("columns"),
                static_cast<int>(tilesetImageHeight / tilesetTileHeight),
                tilesetInfoJson.at("imagewidth"),
                tilesetInfoJson.at("imageheight"),
                tilesetInfoJson.at("tilecount")
            );
            failed = true;
        }
    }
    
    return !failed;
}

void Tilemap::loadLayers(const nlohmann::json& root)
{
    // load map, respecting Z order

    m_TileLayers.resize(m_MapInfo.layerCount);
    m_ObjectLayers.resize(m_MapInfo.layerCount);
    for (size_t zOrder = 0; zOrder < m_MapInfo.layerCount; zOrder++)
    {
        const auto& layerJson = root.at("layers").at(zOrder);

        if (layerJson.at("type") == "tilelayer")
        {
            if (layerJson.at("width") != m_MapInfo.width || layerJson.at("height") != m_MapInfo.height)
                logging::warn("[Tilemap] Layer dimensions do not match map dimensions");
            
            auto& currentLayer = m_TileLayers[zOrder];
            currentLayer.reserve(layerJson.at("data").size());
            
            for (TileGID gid : layerJson.at("data"))
                currentLayer.emplace_back(gid);
        }
        else if (layerJson.at("type") == "objectgroup")
        {
            for (const auto& object : layerJson.at("objects"))
                m_ObjectLayers.at(zOrder).emplace_back(
                    object.at("gid"),
                    object.at("width"), object.at("height"),
                    object.at("x"), object.at("y")
                );
        }
    }
}

void Tilemap::sortTilesetsByGID()
{
    auto compareTilesets = [](const Tileset& lhs, const Tileset& rhs)
                            { return lhs.firstgid < rhs.firstgid; };
    std::sort(m_Tilesets.begin(), m_Tilesets.end(), compareTilesets);
}

void Tilemap::loadRects()
{
    for (const auto& tileLayer : m_TileLayers)
    {
        for (int i = 0; i < tileLayer.size(); i++)
        {
            TileGID gid = tileLayer[i];
            if (gid == 0) continue;
            const Tileset& tileset = getTilesetByGID(gid);
            Position position {
                i % m_MapInfo.width *  m_MapInfo.tileWidth,
                i / m_MapInfo.width * -m_MapInfo.tileHeight
            };
            Size size {
                tileset.imagewidth  / tileset.columns,
                tileset.imageheight / tileset.rows
            };
            m_Rects.emplace(position, size);
        }
    }
}

const Tilemap::Tileset& Tilemap::getTilesetByGID(TileGID gid) const
{
    assert(!m_Tilesets.empty());
    
    if (gid <= 0)
    {
        logging::warn("[Tilemap] Invalid Tile GID {}", gid);
        return m_Tilesets.front();
    }

    // linear search, for now
    for (int i = 0; i < m_Tilesets.size() - 1; i++)
    {
        if (m_Tilesets[i].firstgid <= gid && gid < m_Tilesets[i+1].firstgid)
            return m_Tilesets[i];
    }

    return m_Tilesets.back();
}

glm::vec4 Tilemap::computeTileUV(const Tileset& tileset, TileGID gid)
{
    int tilesetIndex = gid - tileset.firstgid;
    assert(tilesetIndex >= 0);

    int xIndex = tilesetIndex % tileset.columns;
    int yIndex = tilesetIndex / tileset.columns;

    float uPerTile = 1.0f / tileset.columns;
    float vPerTile = 1.0f / tileset.rows;
    
    return glm::vec4{
        uPerTile *  xIndex,
        vPerTile * -yIndex,
        uPerTile * (1 + xIndex),
        vPerTile * (1 - yIndex)
    };
}

void Tilemap::renderTileFromTileset(
    const Renderer& renderer, const Window& window, const Tileset& tileset,
    const glm::vec4& uvRect, const glm::vec2& position) const
{
    glm::vec2 size{
        static_cast<float>(tileset.imagewidth)  / static_cast<float>(tileset.columns),
        static_cast<float>(tileset.imageheight) / static_cast<float>(tileset.rows)
    };

    Sprite sprite{ position, size, &tileset.texture };
    
    renderer.drawSprite(window, sprite, uvRect);
}


} // namespace glgame2d
