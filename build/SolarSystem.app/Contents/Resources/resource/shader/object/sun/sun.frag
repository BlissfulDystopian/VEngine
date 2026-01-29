#version 410 core
out vec4 fragmentColor;

in vec2 TexCoord;

struct Material {
    sampler2D diffuse;
    sampler2D specular;
    sampler2D emission;
    float shininess;
};
uniform Material uMaterial;
void main()
{
    vec4 result = texture(uMaterial.diffuse, TexCoord) + texture(uMaterial.emission, TexCoord);
    fragmentColor = result;
}