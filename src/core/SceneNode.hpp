#pragma once

#include <vector>
#include <glm/glm.hpp>
#include "Transform.hpp"

namespace engine::core 
{
    class SceneNode
    {
    protected :
        Transform                           m_Transform;
        SceneNode*                          m_Parent{nullptr};
        std::vector<SceneNode*>             m_Children;

    public :
        virtual                             ~SceneNode() = default;
        void                                SetParent(SceneNode* parent);
        void                                AddChild(SceneNode* child);

        glm::mat4                           WorldMatrix() const;
        const glm::mat4&                    LocalMatrix() const;
        void                                SetLocalMatrix(const glm::mat4& matrix);
        glm::vec3                           GetWorldPosition() const;

        void                                SetTransform(const Transform& transform);
        void                                SetPosition(const glm::vec3& position);
        void                                SetRotation(const glm::vec3& rotation);
        void                                SetScale(const glm::vec3& scale);

        glm::vec3                           GetPosition() const;
        glm::vec3                           GetRotation() const;
        glm::vec3                           GetScale() const;
    };
}
