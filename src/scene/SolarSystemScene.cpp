#include "SolarSystemScene.hpp"
#include "Renderable.hpp"
#include "OrbitalLine.hpp"
#include "SaturnRing.hpp"
#include "../core/SceneNode.hpp"
#include "../core/ResourcePath.hpp"
#include "../graphics/Camera.hpp"
#include "../graphics/Skybox.hpp"
#include "../graphics/Mesh.hpp"
#include "../graphics/Material.hpp"
#include "../graphics/GeometryGenerator.hpp"
#include "../gl/Shader.hpp"
#include "../gl/Texture.hpp"
#include <glm/glm.hpp>
#include <cmath>

namespace
{
    constexpr float PI = 3.14159265359f;
    constexpr float DEFAULT_ASPECT_RATIO = 16.0f / 9.0f;
}

namespace engine::scene
{
    SolarSystemScene::SolarSystemScene() :
          m_SphereMesh              (nullptr),
          m_RingMesh                (nullptr),
          m_SunShader               (nullptr),
          m_PlanetShader            (nullptr),
          m_RingShader              (nullptr),
          
          m_SunNode                 (nullptr),
          m_MercuryOrbitNode        (nullptr),
          m_VenusOrbitNode          (nullptr),
          m_EarthOrbitNode          (nullptr),
          m_MoonOrbitNode           (nullptr),
          m_MarsOrbitNode           (nullptr),  
          m_JupiterOrbitNode        (nullptr),
          m_SaturnOrbitNode         (nullptr),
          m_UranusOrbitNode         (nullptr),
          m_NeptuneOrbitNode        (nullptr),

          m_SunRotationNode         (nullptr),
          m_MercuryRotationNode     (nullptr),
          m_VenusRotationNode       (nullptr),
          m_EarthRotationNode       (nullptr),
          m_MoonRotationNode        (nullptr),
          m_MarsRotationNode        (nullptr),  
          m_JupiterRotationNode     (nullptr),
          m_SaturnRotationNode      (nullptr),
          m_UranusRotationNode      (nullptr),
          m_NeptuneRotationNode     (nullptr),

          m_MercuryOrbitSpeed       (4.15f),
          m_VenusOrbitSpeed         (1.63f),
          m_EarthOrbitSpeed         (1.0f),
          m_MoonOrbitSpeed          (13.37f),
          m_MarsOrbitSpeed          (0.53f),
          m_JupiterOrbitSpeed       (0.084f),
          m_SaturnOrbitSpeed        (0.034f),
          m_UranusOrbitSpeed        (0.012f),
          m_NeptuneOrbitSpeed       (0.0061f),
    
          m_MercuryRotationSpeed    (0.017f),
          m_VenusRotationSpeed      (-0.0041f),
          m_EarthRotationSpeed      (1.0f),
          m_MoonRotationSpeed       (13.37f),
          m_MarsRotationSpeed       (0.97f),
          m_JupiterRotationSpeed    (2.41f),
          m_SaturnRotationSpeed     (2.25f),
          m_UranusRotationSpeed     (-1.39f),
          m_NeptuneRotationSpeed    (1.49f),
          m_Time                    (0.0f)
    { 
        //...
    }

    SolarSystemScene::~SolarSystemScene()
    {
        for (auto* material : m_Materials)
        {
            delete material;
        }

        for (auto* texture : m_Textures)
        {
            delete texture;
        }

        delete m_SunShader;
        delete m_PlanetShader;
        delete m_RingShader;
        delete m_SphereMesh;
        delete m_RingMesh;

        // m_Root, m_Camera, m_Skybox, m_Renderables, and m_Nodes
        // are cleaned up by the base Scene destructor
    }

    void SolarSystemScene::Setup()
    {
        CreateMeshes();
        CreateShaders();
        CreateTextures();
        CreateMaterials();
        CreateSceneGraph();
        CreateOrbitalLines();
        SetupLighting();

        // Create skybox
        m_Skybox = new graphics::Skybox();
    }

    void SolarSystemScene::Update(float deltaTime)
    {
        m_Time += deltaTime;

        // update rotation
        if(m_MercuryRotationNode)
        {
            m_MercuryRotationNode->SetRotation(glm::vec3(0.0f, m_Time * m_MercuryRotationSpeed, 0.0f));
        }
    
        if(m_VenusRotationNode)
        {
            m_VenusRotationNode->SetRotation(glm::vec3(0.0f, m_Time * m_VenusRotationSpeed, 0.0f));
        }

        if(m_EarthRotationNode)
        {
            m_EarthRotationNode->SetRotation(glm::vec3(0.0f, m_Time * m_EarthRotationSpeed, 0.0f));
        }

        if(m_MarsRotationNode)
        {
            m_MarsRotationNode->SetRotation(glm::vec3(0.0f, m_Time * m_MarsRotationSpeed, 0.0f));
        }

        if(m_JupiterRotationNode)
        {
            m_JupiterRotationNode->SetRotation(glm::vec3(0.0f, m_Time * m_JupiterRotationSpeed, 0.0f));
        }

        if(m_SaturnRotationNode)
        {
            m_SaturnRotationNode->SetRotation(glm::vec3(0.0f, m_Time * m_SaturnRotationSpeed, 0.0f));
        }
        
        if(m_UranusRotationNode)
        {
            m_UranusRotationNode->SetRotation(glm::vec3(0.0f, m_Time * m_UranusRotationSpeed, 0.0f));
        }

        if(m_NeptuneRotationNode)
        {
            m_NeptuneRotationNode->SetRotation(glm::vec3(0.0f, m_Time * m_NeptuneRotationSpeed, 0.0f));
        }


        // Update orbital rotations
        if (m_MercuryOrbitNode)
        {
            m_MercuryOrbitNode->SetRotation(glm::vec3(0.0f, m_Time * m_MercuryOrbitSpeed, 0.0f));
        }

        if (m_VenusOrbitNode)
        {
            m_VenusOrbitNode->SetRotation(glm::vec3(0.0f, m_Time * m_VenusOrbitSpeed, 0.0f));
        }

        if (m_EarthOrbitNode)
        {
            m_EarthOrbitNode->SetRotation(glm::vec3(0.0f, m_Time * m_EarthOrbitSpeed, 0.0f));
        }

        if (m_MoonOrbitNode)
        {
            m_MoonOrbitNode->SetRotation(glm::vec3(0.0f, m_Time * m_MoonOrbitSpeed, 0.0f));
        }

        if (m_MarsOrbitNode)
        {
            m_MarsOrbitNode->SetRotation(glm::vec3(0.0f, m_Time * m_MarsOrbitSpeed, 0.0f));
        }

        if (m_JupiterOrbitNode)
        {
            m_JupiterOrbitNode->SetRotation(glm::vec3(0.0f, m_Time * m_JupiterOrbitSpeed, 0.0f));
        }

        if (m_SaturnOrbitNode)
        {
            m_SaturnOrbitNode->SetRotation(glm::vec3(0.0f, m_Time * m_SaturnOrbitSpeed, 0.0f));
        }

        if (m_UranusOrbitNode)
        {
            m_UranusOrbitNode->SetRotation(glm::vec3(0.0f, m_Time * m_UranusOrbitSpeed, 0.0f));
        }

        if (m_NeptuneOrbitNode)
        {
            m_NeptuneOrbitNode->SetRotation(glm::vec3(0.0f, m_Time * m_NeptuneOrbitSpeed, 0.0f));
        }
    }

    void SolarSystemScene::CreateMeshes()
    {
        // Sphere mesh for planets
        std::vector<Vertex> sphereVertices;
        std::vector<unsigned> sphereIndices;
        engine::graphics::GeometryGenerator::GenerateSphere(1.0f, 50, 50, sphereVertices, sphereIndices);
        m_SphereMesh = new graphics::Mesh(sphereVertices, sphereIndices);

        // Ring mesh for Saturn
        // Inner radius slightly larger than Saturn (scale 5.0), outer radius about 2x
        std::vector<Vertex> ringVertices;
        std::vector<unsigned> ringIndices;
        engine::graphics::GeometryGenerator::GenerateRing(1.0f, 3.0f, 128, ringVertices, ringIndices);
        m_RingMesh = new graphics::Mesh(ringVertices, ringIndices);
    }

    void SolarSystemScene::CreateShaders()
    {
        using core::ResourcePath;

        std::string sunVert = ResourcePath::Get("shader/object/sun/sun.vert");
        std::string sunFrag = ResourcePath::Get("shader/object/sun/sun.frag");
        m_SunShader = new Shader(sunVert.c_str(), sunFrag.c_str());

        std::string planetVert = ResourcePath::Get("shader/object/planet/planet.vert");
        std::string planetFrag = ResourcePath::Get("shader/object/planet/planet.frag");
        m_PlanetShader = new Shader(planetVert.c_str(), planetFrag.c_str());

        std::string ringVert = ResourcePath::Get("shader/object/ring/ring.vert");
        std::string ringFrag = ResourcePath::Get("shader/object/ring/ring.frag");
        m_RingShader = new Shader(ringVert.c_str(), ringFrag.c_str());
    }

    void SolarSystemScene::CreateTextures()
    {
        using core::ResourcePath;

        m_Textures.push_back(new Texture(ResourcePath::Get("texture/sun.jpg")));                // 0
        m_Textures.push_back(new Texture(ResourcePath::Get("texture/mercury.jpg")));            // 1
        m_Textures.push_back(new Texture(ResourcePath::Get("texture/venus.jpg")));              // 2
        m_Textures.push_back(new Texture(ResourcePath::Get("texture/earth.jpg")));              // 3
        m_Textures.push_back(new Texture(ResourcePath::Get("texture/earth_specular.png")));     // 4
        m_Textures.push_back(new Texture(ResourcePath::Get("texture/moon.jpg")));               // 5
        m_Textures.push_back(new Texture(ResourcePath::Get("texture/mars.jpg")));               // 6
        m_Textures.push_back(new Texture(ResourcePath::Get("texture/jupiter.jpg")));            // 7
        m_Textures.push_back(new Texture(ResourcePath::Get("texture/saturn.jpg")));             // 8
        m_Textures.push_back(new Texture(ResourcePath::Get("texture/saturn_ring.png")));        // 9
        m_Textures.push_back(new Texture(ResourcePath::Get("texture/uranus.jpg")));             // 10
        m_Textures.push_back(new Texture(ResourcePath::Get("texture/neptune.jpg")));            // 11
    }

    void SolarSystemScene::CreateMaterials()
    {
        // Sun material
        auto* sunMaterial = new graphics::Material();
        sunMaterial->shader = m_SunShader;
        sunMaterial->diffuse = m_Textures[0];  // sun.jpg
        sunMaterial->specular = nullptr;
        sunMaterial->emission = m_Textures[0];
        sunMaterial->shininess = 1.0f;
        m_Materials.push_back(sunMaterial);

        // Mercury material
        auto* mercuryMaterial = new graphics::Material();
        mercuryMaterial->shader = m_PlanetShader;
        mercuryMaterial->diffuse = m_Textures[1];
        mercuryMaterial->specular = nullptr;
        mercuryMaterial->emission = nullptr;
        mercuryMaterial->shininess = 8.0f;
        m_Materials.push_back(mercuryMaterial);

        // Venus material
        auto* venusMaterial = new graphics::Material();
        venusMaterial->shader = m_PlanetShader;
        venusMaterial->diffuse = m_Textures[2];
        venusMaterial->specular = nullptr;
        venusMaterial->emission = nullptr;
        venusMaterial->shininess = 8.0f;
        m_Materials.push_back(venusMaterial);

        // Earth material
        auto* earthMaterial = new graphics::Material();
        earthMaterial->shader = m_PlanetShader;
        earthMaterial->diffuse = m_Textures[3];
        earthMaterial->specular = nullptr;
        earthMaterial->emission = nullptr;
        earthMaterial->shininess = 32.0f;
        m_Materials.push_back(earthMaterial);

        // Moon material
        auto* moonMaterial = new graphics::Material();
        moonMaterial->shader = m_PlanetShader;
        moonMaterial->diffuse = m_Textures[5];
        moonMaterial->specular = nullptr;
        moonMaterial->emission = nullptr;
        moonMaterial->shininess = 8.0f;
        m_Materials.push_back(moonMaterial);

        // mars material
        auto* marsMaterial = new graphics::Material();
        marsMaterial->shader = m_PlanetShader;
        marsMaterial->diffuse = m_Textures[6];
        marsMaterial->specular = nullptr;
        marsMaterial->emission = nullptr;
        marsMaterial->shininess = 8.0f;
        m_Materials.push_back(marsMaterial);


        // jupiter material
        auto* jupiterMaterial = new graphics::Material();
        jupiterMaterial->shader = m_PlanetShader;
        jupiterMaterial->diffuse = m_Textures[7];
        jupiterMaterial->specular = nullptr;
        jupiterMaterial->emission = nullptr;
        jupiterMaterial->shininess = 8.0f;
        m_Materials.push_back(jupiterMaterial);
    
        // saturn material
        auto* saturnMaterial = new graphics::Material();
        saturnMaterial->shader = m_PlanetShader;
        saturnMaterial->diffuse = m_Textures[8];
        saturnMaterial->specular = nullptr;
        saturnMaterial->emission = nullptr;
        saturnMaterial->shininess = 8.0f;
        m_Materials.push_back(saturnMaterial);

        // uranus material
        auto* uranusMaterial = new graphics::Material();
        uranusMaterial->shader = m_PlanetShader;
        uranusMaterial->diffuse = m_Textures[10];
        uranusMaterial->specular = nullptr;
        uranusMaterial->emission = nullptr;
        uranusMaterial->shininess = 8.0f;
        m_Materials.push_back(uranusMaterial);
    
        // neptune material
        auto* neptuneMaterial = new graphics::Material();
        neptuneMaterial->shader = m_PlanetShader;
        neptuneMaterial->diffuse = m_Textures[11];
        neptuneMaterial->specular = nullptr;
        neptuneMaterial->emission = nullptr;
        neptuneMaterial->shininess = 8.0f;
        m_Materials.push_back(neptuneMaterial);
    }

    void SolarSystemScene::CreateSceneGraph()
    {
        // create world root
        m_Root = new core::SceneNode();

        // sun
        m_SunNode = new core::SceneNode();
        m_SunNode->SetParent(m_Root);
        
        AddNode(m_SunNode);

        auto* sun = new Renderable(m_SphereMesh, m_Materials[0]);
        sun->SetParent(m_SunNode);
        sun->SetScale(glm::vec3(20.0f));
        AddRenderable(sun);
        //-------------------------------------------------------

        // Mercury
        m_MercuryOrbitNode = new core::SceneNode();
        m_MercuryOrbitNode->SetParent(m_Root);
        AddNode(m_MercuryOrbitNode);

        m_MercuryRotationNode = new core::SceneNode();
        m_MercuryRotationNode->SetParent(m_MercuryOrbitNode);
        m_MercuryRotationNode->SetPosition(glm::vec3(25.0f, 0.0f, 0.0f));
        AddNode(m_MercuryRotationNode);

        auto* mercury = new Renderable(m_SphereMesh, m_Materials[1]);
        mercury->SetParent(m_MercuryRotationNode);
        // mercury->SetPosition(glm::vec3(25.0f, 0.0f, 0.0f));
        mercury->SetScale(glm::vec3(0.38f));
        AddRenderable(mercury);
        //-------------------------------------------------------

        // Venus
        m_VenusOrbitNode = new core::SceneNode();
        m_VenusOrbitNode->SetParent(m_Root);
        AddNode(m_VenusOrbitNode);

        m_VenusRotationNode = new core::SceneNode();
        m_VenusRotationNode->SetParent(m_VenusOrbitNode);
        m_VenusRotationNode->SetPosition(glm::vec3(31.0f, 0.0f, 0.0f));
        AddNode(m_VenusRotationNode);

        auto* venus = new Renderable(m_SphereMesh, m_Materials[2]);
        venus->SetParent(m_VenusRotationNode);
        // venus->SetPosition(glm::vec3(31.0f, 0.0f, 0.0f));
        venus->SetScale(glm::vec3(0.95f));
        AddRenderable(venus);
        //-------------------------------------------------------

        // Earth
        m_EarthOrbitNode = new core::SceneNode();
        m_EarthOrbitNode->SetParent(m_Root);
        AddNode(m_EarthOrbitNode);

        m_EarthRotationNode = new core::SceneNode();
        m_EarthRotationNode->SetParent(m_EarthOrbitNode);
        m_EarthRotationNode->SetPosition(glm::vec3(37.0f, 0.0f, 0.0f));
        AddNode(m_EarthRotationNode);

        auto* earth = new Renderable(m_SphereMesh, m_Materials[3]);
        earth->SetParent(m_EarthRotationNode);
        // earth->SetPosition(glm::vec3(37.0f, 0.0f, 0.0f));
        earth->SetScale(glm::vec3(1.0f));
        AddRenderable(earth);
        //-------------------------------------------------------

        // Moon
        m_MoonOrbitNode = new core::SceneNode();
        m_MoonOrbitNode->SetParent(m_EarthOrbitNode);
        m_MoonOrbitNode->SetPosition(glm::vec3(37.0f, 0.0f, 0.0f));
        AddNode(m_MoonOrbitNode);

        auto* moon = new Renderable(m_SphereMesh, m_Materials[4]);
        moon->SetParent(m_MoonOrbitNode);
        moon->SetPosition(glm::vec3(2.0f, 0.0f, 0.0f));
        moon->SetScale(glm::vec3(0.27f));
        AddRenderable(moon);
        //-------------------------------------------------------

        // Mars
        m_MarsOrbitNode = new core::SceneNode();
        m_MarsOrbitNode->SetParent(m_Root);
        AddNode(m_MarsOrbitNode);

        m_MarsRotationNode = new core::SceneNode();
        m_MarsRotationNode->SetParent(m_MarsOrbitNode);
        m_MarsRotationNode->SetPosition(glm::vec3(43.0f, 0.0f, 0.0f));
        AddNode(m_MarsRotationNode);
        
        auto* mars = new Renderable(m_SphereMesh, m_Materials[5]);
        mars->SetParent(m_MarsRotationNode);
        // mars->SetPosition(glm::vec3(43.0f, 0.0f, 0.0f));
        mars->SetScale(glm::vec3(0.53f));
        AddRenderable(mars);
        //-------------------------------------------------------

        // Jupiter
        m_JupiterOrbitNode = new core::SceneNode();
        m_JupiterOrbitNode->SetParent(m_Root);
        AddNode(m_JupiterOrbitNode);

        m_JupiterRotationNode = new core::SceneNode();
        m_JupiterRotationNode->SetParent(m_JupiterOrbitNode);
        m_JupiterRotationNode->SetPosition(glm::vec3(70.0f, 0.0f, 0.0f));
        AddNode(m_JupiterRotationNode);

        auto* jupiter = new Renderable(m_SphereMesh, m_Materials[6]);
        jupiter->SetParent(m_JupiterRotationNode);
        // jupiter->SetPosition(glm::vec3(70.0f, 0.0f, 0.0f));
        jupiter->SetScale(glm::vec3(8.0f));
        AddRenderable(jupiter);
        //-------------------------------------------------------

        // Saturn
        m_SaturnOrbitNode = new core::SceneNode();
        m_SaturnOrbitNode->SetParent(m_Root);
        AddNode(m_SaturnOrbitNode);
        
        m_SaturnRotationNode = new core::SceneNode();
        m_SaturnRotationNode->SetParent(m_SaturnOrbitNode);
        m_SaturnRotationNode->SetPosition(glm::vec3(105.0f, 0.0f, 0.0f));
        AddNode(m_SaturnRotationNode);

        auto* saturn = new Renderable(m_SphereMesh, m_Materials[7]);
        saturn->SetParent(m_SaturnRotationNode);
        // saturn->SetPosition(glm::vec3(105.0f, 0.0f, 0.0f));
        saturn->SetScale(glm::vec3(5.0f));
        AddRenderable(saturn);

        // Saturn's Ring - tilted 27 degrees like real Saturn
        constexpr float SATURN_AXIAL_TILT = 27.0f * PI / 180.0f;  // 27 degrees in radians
        auto* saturnRing = new SaturnRing(m_RingMesh, m_RingShader, m_Textures[9]);
        saturnRing->SetParent(m_SaturnRotationNode);
        saturnRing->SetRotation(glm::vec3(SATURN_AXIAL_TILT, 0.0f, 0.0f));
        saturnRing->SetScale(glm::vec3(5.0f));  // Same scale as Saturn
        AddSaturnRing(saturnRing);
        //-------------------------------------------------------

        // Uranus
        m_UranusOrbitNode = new core::SceneNode();
        m_UranusOrbitNode->SetParent(m_Root);
        AddNode(m_UranusOrbitNode);

        m_UranusRotationNode = new core::SceneNode();
        m_UranusRotationNode->SetParent(m_UranusOrbitNode);
        m_UranusRotationNode->SetPosition(glm::vec3(145.0f, 0.0f, 0.0f));
        AddNode(m_UranusRotationNode);

        auto* uranus = new Renderable(m_SphereMesh, m_Materials[8]);
        uranus->SetParent(m_UranusRotationNode);
        // uranus->SetPosition(glm::vec3(145.0f, 0.0f, 0.0f));
        uranus->SetScale(glm::vec3(4.5f));
        AddRenderable(uranus);

        // uranus belt
        // ... code here
        //-------------------------------------------------------

        // Neptune
        m_NeptuneOrbitNode = new core::SceneNode();
        m_NeptuneOrbitNode->SetParent(m_Root);
        AddNode(m_NeptuneOrbitNode);

        m_NeptuneRotationNode = new core::SceneNode();
        m_NeptuneRotationNode->SetParent(m_NeptuneOrbitNode);
        m_NeptuneRotationNode->SetPosition(glm::vec3(180.0f, 0.0f, 0.0f));
        AddNode(m_NeptuneRotationNode);

        auto* neptune = new Renderable(m_SphereMesh, m_Materials[9]);
        neptune->SetParent(m_NeptuneRotationNode);
        // neptune->SetPosition(glm::vec3(180.0f, 0.0f, 0.0f));
        neptune->SetScale(glm::vec3(4.0f));
        AddRenderable(neptune);


        // Camera
        m_Camera = new graphics::Camera(200.0f, 45.0f, DEFAULT_ASPECT_RATIO, 0.1f, 1000.0f);
        m_Camera->SetParent(m_Root);
    }

    void SolarSystemScene::CreateOrbitalLines()
    {
        // orbital radius that match with planet position
        const float mercuryOrbit  = 25.0f;
        const float venusOrbit    = 31.0f;
        const float earthOrbit    = 37.0f;
        const float marsOrbit     = 43.0f;
        const float jupiterOrbit  = 70.0f;
        const float saturnOrbit   = 105.0f;
        const float uranusOrbit   = 145.0f;
        const float neptuneOrbit  = 180.0f;

        // Create orbital lines with subtle gray color
        glm::vec3 lineColor(0.28);

        auto* mercuryLine = new OrbitalLine(mercuryOrbit, lineColor);
        mercuryLine->SetParent(m_Root);
        AddOrbitalLine(mercuryLine);

        auto* venusLine = new OrbitalLine(venusOrbit, lineColor);
        venusLine->SetParent(m_Root);
        AddOrbitalLine(venusLine);

        auto* earthLine = new OrbitalLine(earthOrbit, lineColor);
        earthLine->SetParent(m_Root);
        AddOrbitalLine(earthLine);

        auto* marsLine = new OrbitalLine(marsOrbit, lineColor);
        marsLine->SetParent(m_Root);
        AddOrbitalLine(marsLine);

        auto* jupiterLine = new OrbitalLine(jupiterOrbit, lineColor);
        jupiterLine->SetParent(m_Root);
        AddOrbitalLine(jupiterLine);

        auto* saturnLine = new OrbitalLine(saturnOrbit, lineColor);
        saturnLine->SetParent(m_Root);
        AddOrbitalLine(saturnLine);

        auto* uranusLine = new OrbitalLine(uranusOrbit, lineColor);
        uranusLine->SetParent(m_Root);
        AddOrbitalLine(uranusLine);

        auto* neptuneLine = new OrbitalLine(neptuneOrbit, lineColor);
        neptuneLine->SetParent(m_Root);
        AddOrbitalLine(neptuneLine);
    }

    void SolarSystemScene::SetupLighting()
    {
        glm::vec3 lightPos(0.0f, 0.0f, 0.0f);
        glm::vec3 lightAmbient(0.2f);
        glm::vec3 lightDiffuse(1.0f, 1.0f, 0.9f);
        glm::vec3 lightSpecular(1.0f, 1.0f, 1.0f);

        m_PlanetShader->Bind();
        m_PlanetShader->SetVec3("uLight.pos", lightPos);
        m_PlanetShader->SetVec3("uLight.ambient", lightAmbient);
        m_PlanetShader->SetVec3("uLight.diffuse", lightDiffuse);
        m_PlanetShader->SetVec3("uLight.specular", lightSpecular);

        // Ring shader lighting (same light settings)
        m_RingShader->Bind();
        m_RingShader->SetVec3("uLight.pos", lightPos);
        m_RingShader->SetVec3("uLight.ambient", lightAmbient);
        m_RingShader->SetVec3("uLight.diffuse", lightDiffuse);
        m_RingShader->SetVec3("uLight.specular", lightSpecular);
    }
}
