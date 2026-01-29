#pragma once
#include "../core/SceneNode.hpp"

class Shader;
class Texture;

namespace engine::graphics
{
    class   Mesh;
}

namespace engine::scene
{
    class SaturnRing : public core::SceneNode
    {
        graphics::Mesh*         m_Mesh;
        Shader*                 m_Shader;
        Texture*                m_Texture;

        public:
                                SaturnRing
                                (
                                    graphics::Mesh*     mesh,
                                    Shader*             shader,
                                    Texture*            texture
                                );

        void                    Draw
                                (
                                    const glm::mat4&    view,
                                    const glm::mat4&    projection,
                                    const glm::vec3&    viewPosition
                                );
    };
}
