#include "SaturnRing.hpp"
#include <glad/glad.h>
#include <glm/gtc/matrix_inverse.hpp>
#include "../graphics/Mesh.hpp"
#include "../gl/Shader.hpp"
#include "../gl/Texture.hpp"

namespace engine::scene
{
    SaturnRing::SaturnRing
    (
        graphics::Mesh*     mesh,
        Shader*             shader,
        Texture*            texture
    ) : 
        m_Mesh              (mesh), 
        m_Shader            (shader), 
        m_Texture           (texture)
    {
        // ...
    }

    void SaturnRing::Draw
    (
        const glm::mat4&    view,
        const glm::mat4&    projection,
        const glm::vec3&    viewPosition
    )
    {
        // Enable blending for transparency
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        
        glm::mat3 normalMat = glm::transpose(glm::inverse(glm::mat3(WorldMatrix())));
        m_Shader->Bind();

        // Set uniforms
        m_Shader->SetMat4("uModel", WorldMatrix());
        m_Shader->SetMat4("uView", view);
        m_Shader->SetMat4("uProjection", projection);
        m_Shader->SetVec3("uViewPos", viewPosition);
        m_Shader->SetMat3("uNormalMat", normalMat);
        m_Shader->SetInt("uRingTexture", 0);
        m_Texture->Bind(GL_TEXTURE0);

        m_Mesh->Bind();
        m_Mesh->Draw();

        glDisable(GL_BLEND);
    }
}
