#version 450 core

layout (location = 0) in vec3 inPosition;

layout(location = 0) out vec3 outPosition;

layout (std140, binding = 0) uniform Matrix
{
	mat4 modelViewProjection;
};

void main()
{
	gl_Position = modelViewProjection * vec4(inPosition, 1.);
	outPosition = vec3(gl_Position) / gl_Position.w;
}