#include "SceneNode.hpp"

namespace engine::core
{
    void SceneNode::SetParent(SceneNode* parent)
    {
        m_Parent = parent;
        parent->AddChild(this);
    }
    
    void SceneNode::AddChild(SceneNode* child)
    {
        m_Children.push_back(child);
        child->m_Parent = this;
    }

    glm::mat4 SceneNode::WorldMatrix() const
    {
        glm::mat4 local = m_Transform.LocalMatrix();

        if (!m_Parent)
            return local;

        return m_Parent->WorldMatrix() * local;
    }

    glm::vec3 SceneNode::GetWorldPosition() const
    {
        glm::mat4 world = WorldMatrix();
        return glm::vec3(world[3]);
    }

    const glm::mat4& SceneNode::LocalMatrix() const
    {
        static glm::mat4 matrix;
        matrix = m_Transform.LocalMatrix();
        return matrix;
    }

    void SceneNode::SetLocalMatrix(const glm::mat4& matrix)
    {
        // for backward compatibility - just set position from matrix
        // note: this loses rotation and scale information
        m_Transform.position = glm::vec3(matrix[3]);
    }

    void SceneNode::SetTransform(const Transform& transform)
    {
        m_Transform = transform;
    }

    void SceneNode::SetPosition(const glm::vec3& position)
    {
        m_Transform.position = position;
    }

    void SceneNode::SetRotation(const glm::vec3& rotation)
    {
        m_Transform.rotation = rotation;
    }

    void SceneNode::SetScale(const glm::vec3& scale)
    {
        m_Transform.scale = scale;
    }

    glm::vec3 SceneNode::GetPosition() const
    {
        return m_Transform.GetPosition();
    }

    glm::vec3 SceneNode::GetRotation() const
    {
        return m_Transform.GetRotation();
    }
    
    glm::vec3 SceneNode::GetScale() const
    {
        return m_Transform.GetScale();
    }
}