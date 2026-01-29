#pragma once
#include <vector>
#include <glm/vec3.hpp>

namespace engine::graphics
{
    class LineMesh
    {
        unsigned            m_VAO;
        unsigned            m_VBO;
        unsigned            m_VertexCount;
    
    public: 
                            LineMesh(const std::vector<glm::vec3>& vertices);
                            ~LineMesh();
        void                Draw() const;
    };
}