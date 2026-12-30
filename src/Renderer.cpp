#include "glgame2d/Renderer.hpp"

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "glgame2d/GLCall.hpp"
#include "glgame2d/OpenGL.hpp"


namespace glgame2d {


Renderer::Renderer()
    : m_Shader{ m_VertexShaderSource, m_FragmentShaderSource }, m_QuadVAO{}
{
    m_Shader.bind();

    // Set the texture unit for use in fragment shader
    GLCall( glUniform1i(m_Shader.uniformLocation("u_Texture"), 0) );

    // enable blending
    GLCall( glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA) );
    GLCall( glEnable(GL_BLEND) );

    // get uniform locations
    m_ModelLoc          = m_Shader.uniformLocation("u_Model");
    m_ViewProjectionLoc = m_Shader.uniformLocation("u_ViewProjection");
    m_UVrectLoc         = m_Shader.uniformLocation("u_UVrect");
}

void Renderer::clear() const
{
    GLCall( glClearColor(0.0f, 0.0f, 0.0f, 0.0f) );
    GLCall( glClear(GL_COLOR_BUFFER_BIT) );
}

void Renderer::clear(const Color &color) const
{
    GLCall( glClearColor(color.red, color.green, color.blue, color.alpha) );
    GLCall( glClear(GL_COLOR_BUFFER_BIT) );
}

void Renderer::setPolygonMode(PolygonMode mode)
{
#ifdef __EMSCRIPTEN__
    // WebGL has no glPolygonMode: everything is drawn filled.
    (void)mode;
#else
    switch (mode)
    {
        case PolygonMode::Fill:
            GLCall( glPolygonMode(GL_FRONT_AND_BACK, GL_FILL) );
            break;
            
        case PolygonMode::Line:
            GLCall( glPolygonMode(GL_FRONT_AND_BACK, GL_LINE) );
            break;

        case PolygonMode::Point:
            GLCall( glPolygonMode(GL_FRONT_AND_BACK, GL_POINT) );
            break;
    }
#endif  // __EMSCRIPTEN__
}

void Renderer::beginScene(const glm::mat4& viewProjection) const
{
    // the correct shader must be bound before uploading uniforms
    m_Shader.bind();
    GLCall( glUniformMatrix4fv(m_ViewProjectionLoc, 1, GL_FALSE, glm::value_ptr(viewProjection)) );
}

void Renderer::drawSprite(const Sprite& sprite, const glm::vec4& uvRect) const
{
    assert(sprite.texture != nullptr);

    glm::mat4 model(1.0f);
    model = glm::translate(model, glm::vec3(sprite.position, 0.0f));
    model = glm::scale(model, glm::vec3(sprite.size, 1.0f));
    
    // draw call
    m_Shader.bind();
    GLCall( glUniform4f(m_UVrectLoc, uvRect[0], uvRect[1], uvRect[2], uvRect[3]) );
    GLCall( glUniformMatrix4fv(m_ModelLoc, 1, GL_FALSE, glm::value_ptr(model)) );
    sprite.texture->bind();
    GLCall( glBindVertexArray(m_QuadVAO.VAO) );
    GLCall( glDrawElements(GL_TRIANGLES, m_QuadVAO.indicesCount, GL_UNSIGNED_INT, 0) );
    GLCall( glBindVertexArray(0) );
}


} // namespace glgame2d
