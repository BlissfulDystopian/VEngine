#include "Camera.hpp"
#include <glm/gtc/matrix_transform.hpp>
#include <algorithm>

namespace engine::graphics
{
    Camera::Camera
    (
        float radius, 
        float fov, 
        float aspectRatio, 
        float nearPlane, 
        float farPlane
    ) : 
        m_Radius        (radius), 
        m_FOV           (fov), 
        m_AspectRatio   (aspectRatio), 
        m_NearPlane     (nearPlane), 
        m_FarPlane      (farPlane)
    {
        UpdateTransform();
    }

    void Camera::ProcessMouseDrag(float dx, float dy)
    {
        m_Yaw   += dx * m_Sensitivity;
        m_Pitch += dy * m_Sensitivity;

        m_Pitch = std::clamp(m_Pitch, -89.0f, 89.0f);

        UpdateTransform();
    }

    void Camera::UpdateTransform()
    {
        float yawRad   = glm::radians(m_Yaw);
        float pitchRad = glm::radians(m_Pitch);

        glm::vec3 offset;
        offset.x = m_Radius * cos(pitchRad) * cos(yawRad);
        offset.y = m_Radius * sin(pitchRad);
        offset.z = m_Radius * cos(pitchRad) * sin(yawRad);

        // Set position using Transform system
        SetPosition(offset);
    }

    glm::mat4 Camera::GetViewMatrix() const
    {
        glm::vec3 eye = GetWorldPosition();
        glm::vec3 target = m_Parent ? 
            m_Parent->GetWorldPosition() : 
            glm::vec3(0.0f);

        return glm::lookAt(eye, target, m_WorldUp);
    }

    glm::mat4 Camera::GetProjectionMatrix() const
    {
        return glm::perspective(glm::radians(m_FOV), m_AspectRatio, m_NearPlane, m_FarPlane);
    }

    void Camera::SetAspectRatio(float aspectRatio)
    {
        m_AspectRatio = aspectRatio;
    }
}
