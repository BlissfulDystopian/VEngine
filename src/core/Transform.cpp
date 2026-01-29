#include "Transform.hpp"
#include <glm/gtc/matrix_transform.hpp>

namespace engine::core 
{
    glm::mat4 Transform::LocalMatrix() const 
    {
        glm::mat4 m(1.0f);
        m = glm::translate(m, position);
        m = glm::rotate(m, rotation.x, {1.0f, 0.0f, 0.0f});
        m = glm::rotate(m, rotation.y, {0.0f, 1.0f, 0.0f});
        m = glm::rotate(m, rotation.z, {0.0f, 0.0f, 1.0f});
        m = glm::scale(m, scale);

        return m;
    }
    glm::vec3 Transform::GetPosition() const
    {
        return this->position;
    }

    glm::vec3 Transform::GetRotation() const
    {
        return this->rotation;
    }
    
    glm::vec3 Transform::GetScale() const
    {
        return this->scale;
    }
}