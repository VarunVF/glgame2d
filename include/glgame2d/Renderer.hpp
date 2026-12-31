#pragma once

#include <glm/glm.hpp>

#include "glgame2d/QuadVAO.hpp"
#include "glgame2d/Shader.hpp"
#include "glgame2d/Sprite.hpp"


namespace glgame2d {


class Renderer
{
public:
    struct Color
    {
        float red   = 0.0f;
        float green = 0.0f;
        float blue  = 0.0f;
        float alpha = 1.0f;
    };

public:
    Renderer();
    
    void clear(const Color& color = Color{0.0f, 0.0f, 0.0f, 1.0f}) const;

    enum class PolygonMode {
        Point,
        Line,
        Fill
    };
    void setPolygonMode(PolygonMode mode);

    /**
     * @brief Begin the renderer scene
     * 
     * This method should be called before making any calls to `drawSprite` during each frame.
     * 
     * @param viewProjection The view-projection matrix (usually taken from a Camera).
     */
    void beginScene(const glm::mat4& viewProjection) const;

    /**
     * @brief Draw a sprite to the screen
     * 
     * This method should be called only after `beginScene` has been called during each frame.
     * 
     * @param sprite Sprite to be drawn
     * @param uvRect The texture coordinates to use for drawing. It is in the
     * form (u0, v0, u1, v1), where (u0, v0) is the top-left and (u1, v1) is
     * the bottom-right of the texture. v = 0 is the top row of the image.
     */
    void drawSprite(const Sprite& sprite, const glm::vec4& uvRect = fullRect) const;

private:
    Shader m_Shader;
    QuadVAO m_QuadVAO;
    unsigned int m_ModelLoc, m_ViewProjectionLoc;
    unsigned int m_UVrectLoc;
    
private:
    static constexpr glm::vec4 fullRect{ 0.0f, 0.0f, 1.0f, 1.0f };

    static constexpr const char* m_VertexShaderSource =
        "#version 330 core\n"
        "layout (location = 0) in vec2 a_Pos;\n"
        "\n"
        "uniform mat4 u_Model;\n"
        "uniform mat4 u_ViewProjection;\n"
        "uniform vec4 u_UVrect;\n"
        "\n"
        "out vec2 TexCoord;\n"
        "\n"
        "void main()\n"
        "{\n"
        "    gl_Position = u_ViewProjection * u_Model * vec4(a_Pos, 0.0, 1.0);\n"
        "    TexCoord = mix(u_UVrect.xy, u_UVrect.zw, a_Pos);\n"
        "}\n";

    static constexpr const char* m_FragmentShaderSource =
        "#version 330 core\n"
        "out vec4 FragColor;\n"
        "\n"
        "in vec2 TexCoord;\n"
        "\n"
        "uniform sampler2D u_Texture;\n"
        "\n"
        "void main()\n"
        "{\n"
        "    FragColor = texture(u_Texture, TexCoord);\n"
        "}\n";
};


} // namespace glgame2d
