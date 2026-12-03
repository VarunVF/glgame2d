#pragma once

#include <glm/glm.hpp>


namespace glgame2d {


class Camera
{
public:
    explicit Camera(glm::vec2 viewportSize);
    
    void setViewport(glm::vec2 size);
    
    void setPosition(glm::vec2 worldPos);
    glm::vec2 getPosition() const;
    
    void move(float dx, float dy);
    
    void setZoom(float zoom);
    float getZoom() const;
    
    glm::mat4 getViewMatrix() const;
    glm::mat4 getProjectionMatrix() const;
    glm::mat4 getViewProjectionMatrix() const;

    glm::vec2 worldToScreen(glm::vec2 world) const;
    glm::vec2 screenToWorld(glm::vec2 screen) const;

private:
    glm::vec2 m_Viewport;
    glm::vec2 m_Position;
    float m_Zoom;
};


} // namespace glgame2d
