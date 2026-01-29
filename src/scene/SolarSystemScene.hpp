#pragma once

#include "../core/Scene.hpp"
#include "../graphics/Mesh.hpp"
#include <vector>

namespace engine::graphics
{
    class Material;
}

class Shader;
class Texture;

namespace engine::scene
{
    class OrbitalLine;

    class SolarSystemScene : public core::Scene
    {
    private:
        // shared resources
        graphics::Mesh*             m_SphereMesh;
        graphics::Mesh*             m_RingMesh;
        Shader*                     m_SunShader;    // light emitter
        Shader*                     m_PlanetShader; // light receiver
        Shader*                     m_RingShader;   // ring with alpha

        // Textures
        std::vector<Texture*>       m_Textures;

        // Materials
        std::vector<graphics::Material*> m_Materials;

        // Orbital nodes 
        core::SceneNode*            m_SunNode;
        core::SceneNode*            m_MercuryOrbitNode;
        core::SceneNode*            m_VenusOrbitNode;
        core::SceneNode*            m_EarthOrbitNode;
        core::SceneNode*            m_MoonOrbitNode;
        core::SceneNode*            m_MarsOrbitNode;
        core::SceneNode*            m_JupiterOrbitNode;
        core::SceneNode*            m_SaturnOrbitNode;
        core::SceneNode*            m_UranusOrbitNode;
        core::SceneNode*            m_NeptuneOrbitNode;

        // Rotational nodes
        core::SceneNode*            m_SunRotationNode;
        core::SceneNode*            m_MercuryRotationNode;
        core::SceneNode*            m_VenusRotationNode;
        core::SceneNode*            m_EarthRotationNode;
        core::SceneNode*            m_MoonRotationNode;
        core::SceneNode*            m_MarsRotationNode;  
        core::SceneNode*            m_JupiterRotationNode;
        core::SceneNode*            m_SaturnRotationNode;
        core::SceneNode*            m_UranusRotationNode;
        core::SceneNode*            m_NeptuneRotationNode;

        // orbital speeds
        float                       m_MercuryOrbitSpeed;
        float                       m_VenusOrbitSpeed;
        float                       m_EarthOrbitSpeed;
        float                       m_MoonOrbitSpeed;
        float                       m_MarsOrbitSpeed;
        float                       m_JupiterOrbitSpeed;
        float                       m_SaturnOrbitSpeed;
        float                       m_UranusOrbitSpeed;
        float                       m_NeptuneOrbitSpeed;

        // rotational speeds
        float                       m_MercuryRotationSpeed;
        float                       m_VenusRotationSpeed;
        float                       m_EarthRotationSpeed;
        float                       m_MoonRotationSpeed; 
        float                       m_MarsRotationSpeed;
        float                       m_JupiterRotationSpeed; 
        float                       m_SaturnRotationSpeed; 
        float                       m_UranusRotationSpeed; 
        float                       m_NeptuneRotationSpeed;  

        // time accumulator
        float                       m_Time;

        // helper methods
        void                        CreateMeshes();
        void                        CreateShaders();
        void                        CreateTextures();
        void                        CreateMaterials();
        void                        CreateSceneGraph();
        void                        CreateOrbitalLines();
        void                        SetupLighting();

    public:
                                    SolarSystemScene();
        virtual                     ~SolarSystemScene();

        void                        Setup() override;
        void                        Update(float deltaTime) override;
    };
}



