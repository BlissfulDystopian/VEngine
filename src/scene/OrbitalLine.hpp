#pragma once
#include "../core/SceneNode.hpp"
#include "../graphics/LineMesh.hpp"
#include "../gl/Shader.hpp"


namespace engine::scene
{   
    class OrbitalLine : public core::SceneNode
    {
        graphics::LineMesh*     m_Mesh;
        Shader*                 m_Shader;
        glm::vec3               m_Color;

    public:
                                OrbitalLine
                                (
                                    float               radius, 
                                    glm::vec3           color = glm::vec3(0.6)
                                );
                                ~OrbitalLine();
        void                    Draw
                                (
                                    const glm::mat4     view,
                                    const glm::mat4&    projection,
                                    const glm::vec3     viewPosition
                                );
    };
}