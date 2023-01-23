#version 450 core

layout (location = 0) in vec3 inPosition;
layout (location = 1) in vec3 inNormal;

layout (location = 0) out vec3 outPosition;
layout (location = 1) out vec3 outNormal;

layout (std140, binding = 0) uniform uniformLayout
{
    mat4 viewProjectionMatrix;
    vec4 ambientColor;
    vec4 diffuseColor;
    vec4 specularColor;
    vec4 data; // shininess, irradiPerp
    vec4 lightDirection;
    vec4 lightColor;
};

void main()
{
	gl_Position = viewProjectionMatrix * vec4(inPosition, 1.);
	outPosition = vec3(gl_Position) / gl_Position.w;
    outNormal = inNormal;
}