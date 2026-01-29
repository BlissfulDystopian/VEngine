#version 410
out vec4 fragmentColor;

struct Material {
    sampler2D diffuse;
    sampler2D specular;
    sampler2D emission;
    float shininess;
};

struct Light {
    vec3 pos;
    vec3 ambient;
    vec3 diffuse;
    vec3 specular;
};

in vec3 Normal;
in vec3 FragPos;
in vec2 TexCoord;

uniform vec3 uViewPos;
uniform Material uMaterial;
uniform Light uLight;

void main()
{
    // ambient
    // ---------
    vec3 ambient = uLight.ambient * vec3(texture(uMaterial.diffuse, TexCoord));
    
    // diffuse 
    // ---------
    vec3 norm = normalize(Normal);
    vec3 lightDir = normalize(uLight.pos - FragPos);
    float diff = max(dot(lightDir, norm), 0.0);
    vec3 diffuse = uLight.diffuse * diff * texture(uMaterial.diffuse, TexCoord).rgb;

    // specular
    // ---------
    vec3 viewDir = normalize(uViewPos - FragPos);
    float spec = 0.0;
    if(diff > 0.0) {
        //? phong
        // vec3 reflectDir = reflect(-lightDir, norm);
        // spec = pow(max(dot(viewDir, reflectDir), 0.0), 32);

        //? blinn-phong
        vec3 halfwayDir = normalize(lightDir + viewDir);
        spec = pow(max(dot(norm, halfwayDir), 0.0), uMaterial.shininess);
    }
    vec3 specular = uLight.specular * spec * texture(uMaterial.specular, TexCoord).rgb;

    vec3 emission = vec3(0.f);
    if(texture(uMaterial.specular, TexCoord).r == 0.f)
    {
        // apply emission
        emission = texture(uMaterial.emission, TexCoord).rgb;
    }
    // output
    // -------
    vec3 result = ambient + diffuse + specular;
    fragmentColor = vec4(result, 1.0);
}