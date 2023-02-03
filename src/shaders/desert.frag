#version 450 core

layout (location = 0) in vec3 inPosition;
layout (location = 1) in vec3 inNormal;

layout (location = 0) out vec4 outColor;

uniform vec4 ambientColor;
uniform vec4 diffuseColor;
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
    vec3 lightDir = normalize(lightDirection.xyz);
    vec3 normal   = normalize(inNormal);

    // Calculate the vector from the fragment to the eye position
    // (origin since this is in "eye" or "camera" space)
    vec3 v = normalize(-inPosition);

    vec3 reflection = reflect(-lightDir, normal);

    float diffuse = max(dot(lightDir, normal), 0.0);

    float specular = 0.0;
    if (dot(lightDir, normal) > 0.0 )
        specular = pow(max(dot(reflection, v), 0.0), shininess);

    outColor = vec4(lightColor.rgb * (ambientColor.rgb + diffuseColor.rgb * diffuse + specularColor.rgb * specular), 1.0);
}