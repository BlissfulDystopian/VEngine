#include "Skybox.hpp"
#include "Camera.hpp"
#include "../core/ResourcePath.hpp"
#include <glad/glad.h>
#include <glm/glm.hpp>
#include "../gl/stb_image.h"
#include <iostream>

namespace engine::graphics
{
    Skybox::Skybox()
    {
        m_Faces = {
            core::ResourcePath::Get("texture/skybox/right.png"),
            core::ResourcePath::Get("texture/skybox/left.png"),
            core::ResourcePath::Get("texture/skybox/top.png"),
            core::ResourcePath::Get("texture/skybox/bottom.png"),
            core::ResourcePath::Get("texture/skybox/front.png"),
            core::ResourcePath::Get("texture/skybox/back.png")
        };

        // load texture
        m_CubemapTexture = LoadCubemap();

        // setup cube
        SetupCubeBuffers();

        // create shader
        std::string vertPath = core::ResourcePath::Get("shader/skybox/skybox.vert");
        std::string fragPath = core::ResourcePath::Get("shader/skybox/skybox.frag");
        m_Shader = new Shader(vertPath.c_str(), fragPath.c_str());
    }

    Skybox::~Skybox()
    {
        glDeleteVertexArrays(1, &m_VAO);
        glDeleteBuffers(1, &m_VBO);
        glDeleteTextures(1, &m_CubemapTexture);
        delete m_Shader;
    }

    unsigned Skybox::LoadCubemap()
    {
        unsigned id;
        glGenTextures(1,&id);
        glBindTexture(GL_TEXTURE_CUBE_MAP, id);
        int width, height, nrChannel;
        for(unsigned i = 0; i < m_Faces.size(); ++i)
        {
            unsigned char* data = stbi_load(m_Faces[i].c_str(), &width, &height, &nrChannel, 0);
            if(data)
            {
                // 2. figure image format
                GLenum format, internalFormat;
                if(nrChannel == 1) {
                    format = GL_RED;
                    internalFormat = GL_R8;
                }   
                else if(nrChannel == 2) {
                    format = GL_RG;
                    internalFormat = GL_RG8;
                }
                else if(nrChannel == 3) {
                    format = GL_RGB;
                    internalFormat = GL_RGB8;
                }   
                else {
                    format = GL_RGBA;
                    internalFormat = GL_RGBA8;
                }

                glTexImage2D
                (
                    GL_TEXTURE_CUBE_MAP_POSITIVE_X + i, 
                    0, 
                    internalFormat, 
                    width, 
                    height, 
                    0, 
                    format, 
                    GL_UNSIGNED_BYTE, 
                    data
                );
            }
            else
            {
                std::cout << "Cubemap tex failed to load at path: " << m_Faces[i] << std::endl;
            }
            stbi_image_free(data);
        }
        glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);

        return id;
    }
    void Skybox::SetupCubeBuffers()
    {
        // cubemap
        glGenVertexArrays(1, &m_VAO);
        glGenBuffers(1, &m_VBO);
        glBindVertexArray(m_VAO);
        glBindBuffer(GL_ARRAY_BUFFER, m_VBO);
        glBufferData(
                GL_ARRAY_BUFFER,
                m_vertexData.size() * sizeof(float),
                m_vertexData.data(),
                GL_STATIC_DRAW
        );

        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
        glEnableVertexAttribArray(0);
    }

    void Skybox::Draw(const Camera& camera)
    {
        glm::mat4 view = glm::mat4(glm::mat3(camera.GetViewMatrix()));
        glm::mat4 proj = camera.GetProjectionMatrix();

        // draw cubeMap
        glDepthFunc(GL_LEQUAL);
        glDepthMask(GL_FALSE);

        m_Shader->Bind();
        m_Shader->SetMat4("uView", view);
        m_Shader->SetMat4("uProjection", proj);

        glBindTexture(GL_TEXTURE_CUBE_MAP, m_CubemapTexture);
        glBindVertexArray(m_VAO);
        glDrawArrays(GL_TRIANGLES, 0, 36);
        
        glDepthMask(GL_TRUE);
        glDepthFunc(GL_LESS);
    }
}