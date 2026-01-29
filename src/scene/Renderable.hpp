// The only class that knows OpenGL (Render API)
#pragma once
#include "../core/SceneNode.hpp"
#include "../graphics/Material.hpp"
#include "../graphics/Mesh.hpp"

namespace engine::scene
{
    class Renderable : public core::SceneNode
    {
        graphics::Mesh*             m_Mesh;
        graphics::Material*         m_Material;

    public:
                                    Renderable
                                    (
                                        graphics::Mesh* mesh,
                                        graphics::Material* material    
                                    );
    void                            Draw
                                    (
                                        const glm::mat4 view, 
                                        const glm::mat4& projection, 
                                        const glm::vec3 viewPosition
                                    );
    };
}
