#version 450 core

layout (location = 0) in vec3 inPosition;
layout (location = 1) in vec3 inNormal;
layout (location = 2) in vec2 inTexturePosition;

layout (location = 0) smooth out vec3 outPosition;
layout (location = 1) smooth out vec3 outNormal;
layout (location = 2) smooth out vec2 outTexturePosition;

layout (std140, binding = 0) uniform uniformLayout
{
    mat4 viewProjectionMatrix;
    vec4 lightDirection;
    vec4 lightColor;
};

layout (std430, binding = 1) buffer Translations
{
	vec4 translations[];
};

void main()
{
	gl_Position        = viewProjectionMatrix * vec4(inPosition + translations[gl_InstanceID].xyz, 1.);
    outPosition        = vec3(gl_Position) / gl_Position.w;
    outNormal          = inNormal;
    outTexturePosition = inTexturePosition;
}