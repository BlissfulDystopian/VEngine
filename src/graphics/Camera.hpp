#pragma once
#include "../core/SceneNode.hpp"
#include <glm/mat4x4.hpp>
#include <glm/vec3.hpp>

namespace engine::graphics
{
    class Camera : public core::SceneNode
    {
        float                   m_Radius;
        float                   m_Yaw           {-90.0f};
        float                   m_Pitch         {0.0f};

        float                   m_Sensitivity   {0.1f};
        glm::vec3               m_WorldUp       {0.0f, 1.0f, 0.0f};

        // projection params
        float                   m_FOV;
        float                   m_AspectRatio;
        float                   m_NearPlane;
        float                   m_FarPlane;

        void                    UpdateTransform();
    public:
                                Camera
                                (
                                    float radius, 
                                    float fov           = 45.0f, 
                                    float aspectRatio   = 16.0f/9.0f, 
                                    float nearPlane     = 0.1f, 
                                    float farPlane      = 100.0f
                                );
        void                    ProcessMouseDrag(float dx, float dy);
        void                    SetAspectRatio(float aspectRatio);
        glm::mat4               GetViewMatrix() const;
        glm::mat4               GetProjectionMatrix() const;
    };
}