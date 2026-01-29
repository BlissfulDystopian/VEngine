#pragma once

#include <string>
#include <glm/mat4x4.hpp>
#include <glm/mat3x3.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>

class Shader 
{
    unsigned                m_id;
public:
                            Shader(const char* vPath, const char* fPath);
                            ~Shader();

    // binding 
    void                    Bind() const;
    void                    Unbind() const;
    unsigned                GetID() const;
    
    // uniform utils
    void                    SetBool(const std::string& name, const bool& value) const;
    void                    SetInt(const std::string& name, const int& value) const;
    void                    SetFloat(const std::string& name, const float& value) const;
    void                    SetVec3(const std::string& name, const glm::vec3& value) const;
    void                    SetVec4(const std::string& name, const glm::vec4& value) const;
    void                    SetMat3(const std::string& name, const glm::mat3x3& value) const;
    void                    SetMat4(const std::string& name, const glm::mat4x4& value) const;
                    
};