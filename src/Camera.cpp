#include "glgame2d/Camera.hpp"

#include <cassert>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>


namespace glgame2d {


Camera::Camera(glm::vec2 viewportSize)
    : m_Viewport{ viewportSize }, m_Position{ 0.0f, 0.0f }, m_Zoom{ 1.0f }
{
    assert(m_Viewport.x != 0.0f);
    assert(m_Viewport.y != 0.0f);
}

void Camera::setViewport(glm::vec2 size)
{
    assert(size.x != 0.0f);
    assert(size.y != 0.0f);

    m_Viewport = size;
}

void Camera::setPosition(glm::vec2 worldPos)
{
    m_Position = worldPos;
}

glm::vec2 Camera::getPosition() const
{
    return m_Position;
}

void Camera::move(float dx, float dy)
{
    m_Position.x += dx;
    m_Position.y += dy;
}

void Camera::setZoom(float zoom)
{
    assert(zoom > 0.0f);
    
    m_Zoom = zoom;
}

float Camera::getZoom() const
{
    return m_Zoom;
}    

glm::mat4 Camera::getViewMatrix() const
{
    // From world space to view space.
    // Move the world, then scale.
    glm::mat4 view(1.0f);
    view = glm::scale(view, glm::vec3(m_Zoom, m_Zoom, 1.0f));
    view = glm::translate(view, glm::vec3(-m_Position, 0.0f));
    return view;
}

glm::mat4 Camera::getProjectionMatrix() const
{
    // From view space to clip space.
    return glm::ortho(-m_Viewport.x/2, m_Viewport.x/2, m_Viewport.y/2, -m_Viewport.y/2);
}

glm::mat4 Camera::getViewProjectionMatrix() const
{
    return getProjectionMatrix() * getViewMatrix();
}

glm::vec2 Camera::worldToScreen(glm::vec2 world) const
{
    glm::vec4 clip = getViewProjectionMatrix() * glm::vec4(world, 0.0f, 1.0f);
    glm::vec2 ndc = glm::vec2(clip) / clip.w;
    return glm::vec2(ndc.x + 1.0f, 1.0f - ndc.y) / 2.0f * m_Viewport;
}

glm::vec2 Camera::screenToWorld(glm::vec2 screen) const
{
    glm::vec2 scaled = screen / m_Viewport * 2.0f;
    glm::vec2 ndc(scaled.x - 1.0f, 1.0f - scaled.y);
    glm::mat4 clipToWorld = glm::inverse(getViewProjectionMatrix());
    glm::vec4 world = clipToWorld * glm::vec4(ndc, 0.0f, 1.0f);
    return glm::vec2(world) / world.w;
}


} // namespace glgame2d
