#pragma once

#include <glm/glm.hpp>

#include "glgame2d/Rect.hpp"
#include "glgame2d/Texture.hpp"


namespace glgame2d {


struct Sprite
{
    Sprite(const glm::vec2& position, const glm::vec2& size, const Texture* texture);
    Sprite(const glm::vec2& position, const glm::vec2& size);
    Sprite();

    Rect toRect() const;
    bool collides(const Sprite& other) const;
    
    // The top-left corner of the sprite
    glm::vec2 position;
    glm::vec2 size;

    // Not owned. Must outlive the sprite, and must be non-null to draw.
    const Texture* texture;
};


} // namespace glgame2d
