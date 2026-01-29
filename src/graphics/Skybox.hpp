#pragma once
#include <vector>
#include <string>

#include "../gl/Shader.hpp"
#include "../core/ResourcePath.hpp"

namespace engine::graphics
{
    class Camera;

    class Skybox
    {
        unsigned                    m_CubemapTexture;
        unsigned                    m_VAO;
        unsigned                    m_VBO;
        Shader*                     m_Shader;
        std::vector<std::string>    m_Faces;
        std::vector<float>          m_vertexData
                                    {
                                        -0.5f, -0.5f, -0.5f,
                                         0.5f, -0.5f, -0.5f,
                                         0.5f,  0.5f, -0.5f,
                                         0.5f,  0.5f, -0.5f,
                                        -0.5f,  0.5f, -0.5f,
                                        -0.5f, -0.5f, -0.5f,

                                        -0.5f, -0.5f,  0.5f,
                                         0.5f, -0.5f,  0.5f,
                                         0.5f,  0.5f,  0.5f,
                                         0.5f,  0.5f,  0.5f,
                                        -0.5f,  0.5f,  0.5f,
                                        -0.5f, -0.5f,  0.5f,

                                        -0.5f,  0.5f,  0.5f,
                                        -0.5f,  0.5f, -0.5f,
                                        -0.5f, -0.5f, -0.5f,
                                        -0.5f, -0.5f, -0.5f,
                                        -0.5f, -0.5f,  0.5f,
                                        -0.5f,  0.5f,  0.5f,

                                         0.5f,  0.5f,  0.5f,
                                         0.5f,  0.5f, -0.5f,
                                         0.5f, -0.5f, -0.5f,
                                         0.5f, -0.5f, -0.5f,
                                         0.5f, -0.5f,  0.5f,
                                         0.5f,  0.5f,  0.5f,

                                        -0.5f, -0.5f, -0.5f,
                                         0.5f, -0.5f, -0.5f,
                                         0.5f, -0.5f,  0.5f,
                                         0.5f, -0.5f,  0.5f,
                                        -0.5f, -0.5f,  0.5f,
                                        -0.5f, -0.5f, -0.5f,

                                        -0.5f,  0.5f, -0.5f,
                                         0.5f,  0.5f, -0.5f,
                                         0.5f,  0.5f,  0.5f,
                                         0.5f,  0.5f,  0.5f,
                                        -0.5f,  0.5f,  0.5f,
                                        -0.5f,  0.5f, -0.5f
                                    };          

        unsigned                    LoadCubemap();
        void                        SetupCubeBuffers();

    public:
                                    Skybox();
                                    ~Skybox();
        void                        Draw(const Camera& camera);
    };
}