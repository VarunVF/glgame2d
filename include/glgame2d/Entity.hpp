#pragma once

#include <glm/glm.hpp>

#include "glgame2d/Sprite.hpp"
#include "glgame2d/Tilemap.hpp"


namespace glgame2d {


class Entity
{
protected:
    struct Contacts
    {
        bool left = false, right = false;
        bool top = false, bottom = false;
    };
    
public:
    /**
     * @brief Construct a new Entity object
     * 
     * Downwards gravity is positive.
     *
     * @param gravity Measured in pixels per second squared
     * @param terminalVelocity Measured in pixels per second
     */
    Entity(Sprite sprite, float gravity = 600.0f, float terminalVelocity = 200.0f);
    virtual ~Entity() = default;

    void move(float dx, float dy);

    /**
     * @param inputVelocity Measured in pixels per second
     */
    void update(float deltaTime, const Tilemap& tilemap, const glm::vec2& inputVelocity);
    
    float x() const { return m_Sprite.position.x; }
    float y() const { return m_Sprite.position.y; }

    bool isOnFloor() const     { return m_Contacts.bottom; }
    bool isOnCeiling() const   { return m_Contacts.top; }
    bool isOnLeftWall() const  { return m_Contacts.left; }
    bool isOnRightWall() const { return m_Contacts.right; }

    void setVelocityY(float velocity) { m_Velocity.y = velocity; }

    bool collides(const Entity& other) const { return m_Sprite.collides(other.m_Sprite); }
    bool collides(const Sprite& sprite) const { return m_Sprite.collides(sprite); }

    const Sprite& getSprite() const { return m_Sprite; }
    Sprite& getSprite()             { return m_Sprite; }

protected:
    Sprite m_Sprite;
    Contacts m_Contacts;
    glm::vec2 m_Displacement;
    glm::vec2 m_Acceleration;
    glm::vec2 m_Velocity;
    float m_TerminalVelocity;
    float m_AirTime;
};


} // namespace glgame2d
