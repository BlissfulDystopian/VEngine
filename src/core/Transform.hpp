#pragma once
#include <glm/vec3.hpp>
#include <glm/mat4x4.hpp>

namespace engine::core
{
    struct Transform 
    {
        glm::vec3               position    {0.0f};
        glm::vec3               rotation    {0.0f};
        glm::vec3               scale       {1.0f};

        glm::mat4               LocalMatrix() const;
        glm::vec3               GetPosition() const;
        glm::vec3               GetRotation() const;
        glm::vec3               GetScale() const;
    };
}
