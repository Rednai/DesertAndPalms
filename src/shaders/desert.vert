#version 450 core

layout (location = 0) in vec3 inPosition;
layout (location = 1) in vec3 inNormal;

layout (location = 0) smooth out vec3 outPosition;
layout (location = 1) smooth out vec3 outNormal;

layout (std140, binding = 0) uniform uniformLayout
{
    mat4 viewProjectionMatrix;
    vec4 lightDirection;
    vec4 lightColor;
};

void main()
{
	gl_Position = viewProjectionMatrix * vec4(inPosition, 1.);
	outPosition = inPosition;
    outNormal   = inNormal;
}