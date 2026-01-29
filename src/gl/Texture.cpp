#include <iostream>
#include "Texture.hpp"
#include "stb_image.h"

Texture::Texture(const std::string& path, const GLenum& target) :
    m_id        (0), 
    m_filepath  (path), 
    m_target    (target), 
    m_width     (0), 
    m_height    (0), 
    m_channel   (0)
{
    // 1. load image
    stbi_set_flip_vertically_on_load(GL_TRUE);
    unsigned char* bytes = stbi_load(m_filepath.c_str(), &m_width, &m_height, &m_channel, 0);
    if(!bytes)
    {
        std::cerr << "ERROR::TEXTURE - Failed to Load Image!" << std::endl;
    }

    // 2. figure image format
    GLenum format, internalFormat;
    if(m_channel == 1) {
        format = GL_RED;
        internalFormat = GL_R8;
    }   
    else if(m_channel == 2) {
        format = GL_RG;
        internalFormat = GL_RG8;
    }
    else if(m_channel == 3) {
        format = GL_RGB;
        internalFormat = GL_RGB8;
    }   
    else {
        format = GL_RGBA;
        internalFormat = GL_RGBA8;
    }
    
    // Generate texture
    glGenTextures(1, &m_id);
    Bind();

    // wrapping and filtering
    glTexParameteri(target, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(target, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(target, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(target, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);

    // finding image alignment
    glPixelStorei(GL_UNPACK_ALIGNMENT, ComputeUnpackAlignment());

    // - store image data to GPU
    glTexImage2D(target, 0, internalFormat, m_width, m_height, 0, format, GL_UNSIGNED_BYTE, bytes);
    
    // - generate mipmap
    glGenerateMipmap(target);
    stbi_image_free(bytes);
}

Texture::~Texture()
{
    glDeleteTextures(1, &m_id);
}
void Texture::Bind(const GLenum& unit) const
{
    glActiveTexture(unit);
    glBindTexture(m_target, m_id);
}
void Texture::Unbind(const GLenum& unit) const
{
    glActiveTexture(unit);
    glBindTexture(m_target, 0);
}
int Texture::GetWidth() const 
{
    return m_width;
}
int Texture::GetHeight() const 
{
    return m_height;
}
int Texture::ComputeUnpackAlignment()
{
    int rowSize = m_width * m_channel;  // width = px, channel = byte / px
    int alignment = 8;
    while(alignment > 1)
    {
        if(rowSize % alignment == 0) break;
        alignment /= 2; 
    }
    return alignment;
}
