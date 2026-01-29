#pragma once
#include "../include/glad/glad.h"
#include <string>
#include <vector>

class Texture 
{
    unsigned                    m_id;
    std::string                 m_filepath;
    GLenum                      m_target;
    int                         m_width; 
    int                         m_height; 
    int                         m_channel;

    // internal helper
    int                         ComputeUnpackAlignment();
public:
                                Texture
                                (
                                    const std::string& path, 
                                    const GLenum& target = GL_TEXTURE_2D
                                );
                                ~Texture();
    void                        Bind(const GLenum& unit = GL_TEXTURE0) const;
    void                        Unbind(const GLenum& unit = GL_TEXTURE0) const;
    int                         GetWidth() const;
    int                         GetHeight() const;
};