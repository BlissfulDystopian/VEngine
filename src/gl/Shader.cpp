#ifdef __APPLE__
#define GL_SILENCE_DEPRECATION
#endif

#include "Shader.hpp"
#include <glm/gtc/type_ptr.hpp>
#include <glad/glad.h>
#include <fstream>
#include <sstream>
#include <iostream>


Shader::Shader(const char* vPath, const char* fPath)
{
    // 1. Retreive vertex/fragment source code from file path
    std::string vertexFile, fragmentFile;
    std::ifstream iVert(vPath), iFrag(fPath);

    if (!iVert.is_open())
    {
        std::cerr << "ERROR::SHADER - Failed to open vertex shader: "
                  << vPath << std::endl;
        return;
    }

    if (!iFrag.is_open())
    {
        std::cerr << "ERROR::SHADER - Failed to open fragment shader: "
                  << fPath << std::endl;
        return;
    }
    
    // read file
    std::stringstream vStream, fStream;
    vStream << iVert.rdbuf();
    fStream << iFrag.rdbuf();
    
    vertexFile = vStream.str();
    fragmentFile = fStream.str();
    
    iVert.close();
    iFrag.close();
    
    const char* vertexSource = vertexFile.c_str();
    const char* fragmentSource = fragmentFile.c_str();

    // 2. compile shader
    int success;
    char infolog[512];
    unsigned vertex = glCreateShader(GL_VERTEX_SHADER);
    unsigned fragment = glCreateShader(GL_FRAGMENT_SHADER);
   
    glShaderSource(vertex, 1, &vertexSource, nullptr);
    glCompileShader(vertex);

    glGetShaderiv(vertex, GL_COMPILE_STATUS, &success);
    if(!success) 
    {
        glGetShaderInfoLog(vertex, 512, nullptr, infolog);
        std::cerr 
            << "ERROR::SHADER::VERTEX - Failed to Compile Vertex Shader\n" 
            << infolog 
            << std::endl;
    }
    glShaderSource(fragment, 1, &fragmentSource, nullptr);
    glCompileShader(fragment);

    glGetShaderiv(fragment, GL_COMPILE_STATUS, &success);
    if(!success) 
    {
        glGetShaderInfoLog(fragment, 512, nullptr, infolog);
        std::cerr 
            << "ERROR::SHADER::FRAGMENT - Failed to Compile Fragment Shader\n" 
            << infolog 
            << std::endl;
    }

    // 3. Create programs
    m_id = glCreateProgram();
    glAttachShader(m_id, vertex);
    glAttachShader(m_id, fragment);
    glLinkProgram(m_id);
    glGetProgramiv(m_id, GL_LINK_STATUS, &success);
    if(!success) 
    {
        glGetProgramInfoLog(m_id, 512, nullptr, infolog);
        std::cerr 
            << "ERROR::SHADER::PROGRAM - Failed to Link Program!\n" 
            << infolog 
            << std::endl;
    }
    glDeleteShader(vertex);
    glDeleteShader(fragment);
}

Shader::~Shader() 
{
    glDeleteProgram(m_id);
}

void Shader::Bind() const 
{
    glUseProgram(m_id);
}

void Shader::Unbind() const 
{
    glUseProgram(0);
}

unsigned Shader::GetID() const 
{
    return m_id;
}

void 
Shader::SetBool(const std::string& name, const bool& value) const 
{
    glUniform1i(glGetUniformLocation(m_id, name.c_str()), (int)value);
}

void
Shader::SetInt(const std::string& name, const int& value) const 
{
    glUniform1i(glGetUniformLocation(m_id, name.c_str()), value);
}

void 
Shader::SetFloat(const std::string& name, const float& value) const 
{
    glUniform1f(glGetUniformLocation(m_id, name.c_str()), value);
}

void 
Shader::SetVec3(const std::string& name, const glm::vec3& value) const
{
    glUniform3fv(glGetUniformLocation(m_id, name.c_str()), 1, glm::value_ptr(value));
}

void 
Shader::SetVec4(const std::string& name, const glm::vec4& value) const
{
    glUniform4fv(glGetUniformLocation(m_id, name.c_str()), 1, glm::value_ptr(value));
}

void 
Shader::SetMat3(const std::string& name, const glm::mat3x3& value) const
{
    glUniformMatrix3fv(glGetUniformLocation(m_id, name.c_str()), 1, GL_FALSE, glm::value_ptr(value));
}

void 
Shader::SetMat4(const std::string& name, const glm::mat4x4& value) const
{
    glUniformMatrix4fv(glGetUniformLocation(m_id, name.c_str()), 1, GL_FALSE, glm::value_ptr(value));
}

