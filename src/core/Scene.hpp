#pragma once

#include <vector>

namespace engine::graphics
{
    class           Camera;
    class           Skybox;
    class           Renderer;
}

namespace engine::scene
{
    class           Renderable;
    class           OrbitalLine;
    class           SaturnRing;
}

namespace engine::core
{
    class SceneNode;

    class Scene
    {
    protected:
        SceneNode*                                  m_Root;
        graphics::Camera*                           m_Camera;
        graphics::Skybox*                           m_Skybox;
        std::vector<scene::Renderable*>             m_Renderables;
        std::vector<scene::OrbitalLine*>            m_OrbitalLines;
        std::vector<scene::SaturnRing*>             m_SaturnRings;
        std::vector<SceneNode*>                     m_Nodes;

    public:
                                                    Scene();
        virtual                                     ~Scene();

        // override these in derived scenes
        virtual void                                Setup() = 0;
        virtual void                                Update(float deltaTime) = 0;

        void                                        Render(graphics::Renderer& renderer);

        graphics::Camera*                           GetCamera() const { return m_Camera; }
        graphics::Skybox*                           GetSkybox() const { return m_Skybox; }
        SceneNode*                                  GetRoot() const { return m_Root; }
        const std::vector<scene::Renderable*>&      GetRenderables() const { return m_Renderables; }
        const std::vector<scene::OrbitalLine*>&     GetOrbitalLines() const { return m_OrbitalLines; }

        // helper to add objects
        void                                        AddRenderable(scene::Renderable* renderable);
        void                                        AddOrbitalLine(scene::OrbitalLine* orbitalLine);
        void                                        AddSaturnRing(scene::SaturnRing* ring);
        void                                        AddNode(SceneNode* node);
    };
}
