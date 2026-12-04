#pragma once

#include <glm/glm.hpp>


namespace glgame2d {


class Camera
{
public:
    /**
     * @brief Construct a new Camera object
     * 
     * @param viewportSize The viewport size, usually the window size. Dimensions must be nonzero.
     */
    explicit Camera(glm::vec2 viewportSize);
    
    /**
     * @brief Set the viewport for the camera
     * 
     * @param size The new viewport size, usually the window size. Dimensions must be nonzero.
     */
    void setViewport(glm::vec2 size);
    
    /**
     * @brief Set the camera position
     * 
     * The camera's position is the world point at the screen's centre.
     */
    void setPosition(glm::vec2 worldPos);

    /**
     * @brief Get the camera position
     * 
     * The camera's position is the world point at the screen's centre.
     */
    glm::vec2 getPosition() const;
    
    /**
     * @brief Add a displacement to the camera's position
     */
    void move(float dx, float dy);
    
    /**
     * @brief Set the zoom of the camera
     * 
     * A zoom more than 1.0 zooms in, while a zoom factor less than 1.0 zooms out.
     * Zoom must be positive.
     */
    void setZoom(float zoom);

    /**
     * @brief Get the zoom of the camera
     * 
     * A zoom more than 1.0 zooms in, while a zoom factor less than 1.0 zooms out.
     */
    float getZoom() const;
    
    glm::mat4 getViewMatrix() const;
    glm::mat4 getProjectionMatrix() const;
    glm::mat4 getViewProjectionMatrix() const;

    /**
     * @brief Convert a point from world space to screen space
     * 
     * Uses window pixels with a top-left origin.
     */
    glm::vec2 worldToScreen(glm::vec2 world) const;

    /**
     * @brief Convert a point from screen space to world space
     * 
     * Uses window pixels with a top-left origin.
     */
    glm::vec2 screenToWorld(glm::vec2 screen) const;

private:
    glm::vec2 m_Viewport;
    glm::vec2 m_Position;
    float m_Zoom;
};


} // namespace glgame2d
