#include "Renderer.hpp"
#include "../scene/Renderable.hpp"
#include "../scene/OrbitalLine.hpp"

namespace engine::graphics
{
    void Renderer::Draw
    (
        const std::vector<scene::Renderable*>& objects,
        const Camera& camera
    )
    {
        glm::mat4 view = camera.GetViewMatrix();
        glm::mat4 projection = camera.GetProjectionMatrix();
        glm::vec3 viewPosition = camera.GetWorldPosition();

        for(auto* o : objects)
        {
            o->Draw(view, projection, viewPosition);
        }
    }

    void Renderer::Draw
    (
        const std::vector<scene::OrbitalLine*>& orbitalLines,
        const Camera& camera
    )
    {
        glm::mat4 view = camera.GetViewMatrix();
        glm::mat4 projection = camera.GetProjectionMatrix();
        glm::vec3 viewPosition = camera.GetWorldPosition();

        for(auto* line : orbitalLines)
        {
            line->Draw(view, projection, viewPosition);
        }
    }
}