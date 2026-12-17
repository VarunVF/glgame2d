#include "glgame2d/Entity.hpp"

#include "glgame2d/Rect.hpp"
#include "glgame2d/Tilemap.hpp"


namespace glgame2d {


Entity::Entity(Sprite sprite, float gravity, float terminalVelocity)
    : m_Sprite{ std::move(sprite) },
    m_Contacts{},
    m_Displacement{ m_Sprite.position },
    m_Acceleration{ 0.0f, gravity },
    m_Velocity{ 0.0f, 0.0f },
    m_TerminalVelocity{ terminalVelocity },
    m_AirTime{ 0.0f }
{
}

void Entity::move(float dx, float dy)
{
    m_Sprite.position.x += dx;
    m_Sprite.position.y += dy;
}

void Entity::update(float deltaTime, const Tilemap& tilemap, const glm::vec2& inputVelocity)
{
    m_Contacts = {};

    // Euler Integration
    m_Velocity.y = std::fmin(m_TerminalVelocity, m_Velocity.y + m_Acceleration.y * deltaTime);

    const glm::vec2 frameMovement = (inputVelocity + m_Velocity) * deltaTime;

    // - Update displacement, then set render rect at the end
    // - Move the sprite first
    // - Collide the sprite with each rect
    // - Resolve collision by moving the sprite back

    // Handle horizontal collision
    m_Displacement.x += frameMovement.x;
    Rect entityRect = m_Sprite.toRect();
    entityRect.x = m_Displacement.x;
    Tilemap::SpriteList colliders = tilemap.physicsSpritesAround(entityRect);
    for (const Sprite& sprite : colliders)
    {
        Rect rect = sprite.toRect();
        if (entityRect.collides(rect))
        {
            if (frameMovement.x > 0) {
                entityRect.x = rect.x - entityRect.w;
                m_Contacts.right = true;
            }
            else if (frameMovement.x < 0) {
                entityRect.x = rect.x + rect.w;
                m_Contacts.left = true;
            }
            m_Displacement.x = entityRect.x;
        }
    }

    // Handle vertical collision
    m_Displacement.y += frameMovement.y;
    entityRect = m_Sprite.toRect();
    entityRect.y = m_Displacement.y;
    colliders = tilemap.physicsSpritesAround(entityRect);
    for (const Sprite& sprite : colliders)
    {
        Rect rect = sprite.toRect();
        if (entityRect.collides(rect))
        {
            if (frameMovement.y > 0) {
                entityRect.y = rect.y - entityRect.h;
                m_Contacts.bottom = true;
            }
            else if (frameMovement.y < 0) {
                entityRect.y = rect.y + rect.h;
                m_Contacts.top = true;
            }
            m_Displacement.y = entityRect.y;
        }
    }

    // Reset velocities, wall jumps, etc ...
    if (m_Contacts.left || m_Contacts.right)
        m_Velocity.x = 0.0f;
    if (m_Contacts.top || m_Contacts.bottom)
        m_Velocity.y = 0.0f;
    
    if (m_Contacts.bottom)
        m_AirTime = 0;
    else
        m_AirTime += deltaTime;

    // Set position for drawing
    m_Sprite.position = m_Displacement;
}


} // namespace glgame2d
