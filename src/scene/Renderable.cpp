// menggabungkan transform, mesh, dan material
#include "Renderable.hpp"
#include <glm/gtc/matrix_inverse.hpp>

namespace engine::scene
{
    Renderable::Renderable
    (
        graphics::Mesh*     mesh,
        graphics::Material* material
    ) : 
        m_Mesh      (mesh), 
        m_Material  (material) 
    { 
        // ...
    }

    void Renderable::Draw
    (
        const glm::mat4     view, 
        const glm::mat4&    projection, 
        const glm::vec3     viewPosition
    )
    {
        auto* shader = m_Material->shader;
        
        m_Material->Bind();
        
        shader->SetMat4("uModel", WorldMatrix());
        shader->SetMat4("uView", view);
        shader->SetMat4("uProjection", projection);
        shader->SetVec3("uViewPos", viewPosition);

        glm::mat3 normalMat = glm::transpose(glm::inverse(glm::mat3(WorldMatrix())));
        shader->SetMat3("uNormalMat", normalMat);

        m_Mesh->Bind();
        m_Mesh->Draw();
    }
}
