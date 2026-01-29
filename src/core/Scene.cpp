#include "Scene.hpp"
#include "SceneNode.hpp"
#include "../graphics/Camera.hpp"
#include "../graphics/Skybox.hpp"
#include "../graphics/Renderer.hpp"
#include "../scene/Renderable.hpp"
#include "../scene/OrbitalLine.hpp"
#include "../scene/SaturnRing.hpp"

namespace engine::core
{
    Scene::Scene(): 
        m_Root      (nullptr),
        m_Camera    (nullptr), 
        m_Skybox    (nullptr)
    {
        // ...
    }

    Scene::~Scene()
    {
        for (auto* renderable : m_Renderables)
        {
            delete renderable;
        }
        m_Renderables.clear();

        for (auto* orbitalLine : m_OrbitalLines)
        {
            delete orbitalLine;
        }
        m_OrbitalLines.clear();

        for (auto* ring : m_SaturnRings)
        {
            delete ring;
        }
        m_SaturnRings.clear();

        for (auto* node : m_Nodes)
        {
            delete node;
        }
        m_Nodes.clear();

        delete m_Camera;
        delete m_Skybox;
        delete m_Root;
    }

    void Scene::Render(graphics::Renderer& renderer)
    {
        if (m_Camera)
        {
            renderer.Draw(m_Renderables, *m_Camera);
            renderer.Draw(m_OrbitalLines, *m_Camera);

            // Draw Saturn rings (with alpha blending)
            glm::mat4 view = m_Camera->GetViewMatrix();
            glm::mat4 projection = m_Camera->GetProjectionMatrix();
            glm::vec3 viewPos = m_Camera->GetWorldPosition();
            for (auto* ring : m_SaturnRings)
            {
                ring->Draw(view, projection, viewPos);
            }

            if (m_Skybox)
            {
                m_Skybox->Draw(*m_Camera);
            }
        }
    }

    void Scene::AddRenderable(engine::scene::Renderable* renderable)
    {
        m_Renderables.push_back(renderable);
    }

    void Scene::AddOrbitalLine(engine::scene::OrbitalLine* orbitalLine)
    {
        m_OrbitalLines.push_back(orbitalLine);
    }

    void Scene::AddSaturnRing(engine::scene::SaturnRing* ring)
    {
        m_SaturnRings.push_back(ring);
    }

    void Scene::AddNode(SceneNode* node)
    {
        m_Nodes.push_back(node);
    }
}
