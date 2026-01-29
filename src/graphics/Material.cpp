#include "Material.hpp"

namespace engine::graphics
{
    void Material::Bind() const
    {
        shader->Bind();
        if(diffuse)
        {
            shader->SetInt("uMaterial.diffuse", 0);
            diffuse->Bind(GL_TEXTURE0);
        }
        if(specular)
        {
            shader->SetInt("uMaterial.specular", 1);
            specular->Bind(GL_TEXTURE1);
        }
        if(emission)
        {
            shader->SetInt("uMaterial.emission", 2);
            emission->Bind(GL_TEXTURE2);
        }

        shader->SetFloat("uMaterial.shininess", shininess);
    }
}