#version 410 core

out vec4 fragmentColor;

in vec3 TexCoord;

uniform samplerCube skybox;

void main()
{
    fragmentColor = texture(skybox, TexCoord);
}