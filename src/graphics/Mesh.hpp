#pragma once
#include <vector>

#include <glm/vec2.hpp>
#include <glm/vec3.hpp>

struct Vertex 
{
    glm::vec3                   pos;
    glm::vec3                   normal;
    glm::vec2                   uv;
};

namespace engine::graphics
{
    class Mesh
    {
        unsigned                m_VAO           {0}; 
        unsigned                m_VBO           {0};
        unsigned                m_EBO           {0};
        unsigned                m_IndexCount    {0};
    
    public:
                                Mesh(
                                    const std::vector<Vertex>&      vertices,
                                    const std::vector<unsigned>&    indices
                                );
                                ~Mesh();
        void                    Bind() const;
        void                    Draw() const;
    };
}