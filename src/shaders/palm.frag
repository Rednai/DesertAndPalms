#version 450 core

layout (location = 0) in vec3 inPosition;
layout (location = 1) in vec3 inNormal;
layout (location = 2) in vec2 inTexturePosition;

layout (location = 0) out vec4 outColor;

uniform vec4 ambientColorTrunk;
uniform vec4 diffuseColorTrunk;
uniform vec4 ambientColorLeaf;
uniform vec4 diffuseColorLeaf;
uniform vec4 specularColor;
uniform float shininess;

layout (std140, binding = 0) uniform uniformLayout
{
    mat4 viewProjectionMatrix;
    vec4 lightDirection;
    vec4 lightColor;
};

void main()
{
    vec3 ambientColor = (inTexturePosition.x == 0.0 && inTexturePosition.y == 0.0 ? ambientColorLeaf : ambientColorTrunk).rgb;
    vec3 diffuseColor = (inTexturePosition.x == 0.0 && inTexturePosition.y == 0.0 ? diffuseColorLeaf : diffuseColorTrunk).rgb;
    vec3 normal;

    if (gl_FrontFacing)
        normal = normalize(-inNormal);
    else
        normal = normalize(inNormal);
    
    vec3 lightDir = normalize(lightDirection.xyz);

    // Calculate the vector from the fragment to the eye position
    // (origin since this is in "eye" or "camera" space)
    vec3 v = normalize(-inPosition);

    vec3 reflection = reflect(-lightDir, normal);

    float diffuse = max(dot(lightDir, normal), 0.0);

    float specular = 0.0;
    if (dot(lightDir, normal) > 0.0 )
        specular = pow(max(dot(reflection, v), 0.0), shininess);

    outColor = vec4(lightColor.rgb * (ambientColor + diffuseColor * diffuse + specularColor.rgb * specular), 1.0);
}