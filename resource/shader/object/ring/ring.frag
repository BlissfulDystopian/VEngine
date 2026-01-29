#version 410 core
out vec4 fragmentColor;

struct Light {
    vec3 pos;
    vec3 ambient;
    vec3 diffuse;
    vec3 specular;
};

in vec3 Normal;
in vec3 FragPos;
in vec2 TexCoord;

uniform sampler2D uRingTexture;
uniform vec3 uViewPos;
uniform Light uLight;

void main()
{
    // Sample texture with alpha
    vec4 texColor = texture(uRingTexture, TexCoord);

    // Discard fully transparent fragments
    if (texColor.a < 0.1)
        discard;

    // Calculate directions
    vec3 lightDir = normalize(uLight.pos - FragPos);
    vec3 viewDir = normalize(uViewPos - FragPos);
    vec3 norm = normalize(Normal);

    // For rings, use radial direction from center for per-fragment variation
    // This creates smooth lighting across the ring surface
    vec3 radialDir = normalize(FragPos - uLight.pos);
    radialDir.y = 0.0;  // Project onto ring plane
    radialDir = normalize(radialDir);

    // Diffuse: combine plane normal with radial direction for variation
    // The ring scatters light, so use a softer falloff
    float normalFactor = abs(dot(lightDir, norm));  // How much ring faces the light
    float radialFactor = max(dot(-radialDir, lightDir), 0.0);  // Radial gradient from sun

    // Blend between uniform lighting and radial gradient
    // This simulates light scattering through the ring particles
    float diff = mix(0.5, 1.0, radialFactor) * mix(0.6, 1.0, normalFactor);

    // Ambient - slightly higher for translucent rings
    vec3 ambient = uLight.ambient * texColor.rgb * 1.2;

    // Diffuse with soft falloff
    vec3 diffuse = uLight.diffuse * diff * texColor.rgb;

    // Subtle specular - rings don't have strong specular
    vec3 halfwayDir = normalize(lightDir + viewDir);
    float spec = pow(max(abs(dot(norm, halfwayDir)), 0.0), 32.0);
    vec3 specular = uLight.specular * spec * 0.1 * texColor.rgb;

    // Fresnel-like effect: rings look brighter at glancing angles
    float fresnel = 1.0 - abs(dot(viewDir, norm));
    fresnel = pow(fresnel, 2.0) * 0.3;

    // Final color
    vec3 result = ambient + diffuse + specular + fresnel * texColor.rgb;
    fragmentColor = vec4(result, texColor.a);
}
