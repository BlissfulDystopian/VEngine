#include "OrbitalLine.hpp"
#include "../graphics/GeometryGenerator.hpp"
#include "../core/ResourcePath.hpp"
#include <glm/gtc/matrix_transform.hpp>

namespace engine::scene
{
    OrbitalLine::OrbitalLine(float radius, glm::vec3 color) : 
        m_Mesh      (nullptr), 
        m_Shader    (nullptr), 
        m_Color     (color)
    {
        // generate circle vertices
        std::vector<glm::vec3> vertices;
        graphics::GeometryGenerator::GenerateCircle(radius, 128, vertices);

        // create line mesh
        m_Mesh = new graphics::LineMesh(vertices);

        // load the line shader
        std::string vertPath = core::ResourcePath::Get("shader/orbital_line/line.vert");
        std::string fragPath = core::ResourcePath::Get("shader/orbital_line/line.frag");
        m_Shader = new Shader(vertPath.c_str(), fragPath.c_str());
    }

    OrbitalLine::~OrbitalLine()
    {
        delete m_Mesh;
        delete m_Shader;
    }

    void OrbitalLine::Draw
    (
        const glm::mat4     view, 
        const glm::mat4&    projection, 
        const glm::vec3     viewPosition
    )
    {
        (void)viewPosition; // compiler warning suppression

        m_Shader->Bind();
        m_Shader->SetMat4("uModel", WorldMatrix());
        m_Shader->SetMat4("uView", view);
        m_Shader->SetMat4("uProjection", projection);
        m_Shader->SetVec3("uColor", m_Color);

        m_Mesh->Draw();
    }
}
