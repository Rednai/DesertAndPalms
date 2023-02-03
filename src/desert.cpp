#include <desert.hpp>
#include <glutils.hpp>

BEGIN_VISUALIZER_NAMESPACE

/// <summary>
/// Initialize desert object
/// </summary>
/// <returns>True if succeded, false otherwise.</returns>
bool Desert::Initialize()
{
	// Set object file path
	m_objPath = DESERT_FILE_PATH;

	// Call parent initialize
	if (!Object::Initialize()) return false;

	// Create and compile object shader
	if (!CreateProgram(m_ShaderProgram, "../../src/shaders/desert.vert", "../../src/shaders/desert.frag")) return false;

	return true;
}

/// <summary>
/// Render the desert object
/// </summary>
void Desert::Render()
{
	// Use the object program and set all uniform values
	GL_CALL(glUseProgram, m_ShaderProgram);

	GLint ambientColor	= glGetUniformLocation(m_ShaderProgram, "ambientColor");
	GLint diffuseColor	= glGetUniformLocation(m_ShaderProgram, "diffuseColor");
	GLint specularColor = glGetUniformLocation(m_ShaderProgram, "specularColor");
	GLint shininess		= glGetUniformLocation(m_ShaderProgram, "shininess");

	glUniform4f(ambientColor, 0.20f, 0.09f, 0.0f, 1.0f);
	glUniform4f(diffuseColor, 0.87f, 0.86f, 0.67f, 1.0f);
	glUniform4f(specularColor, 0.0f, 0.0f, 0.0f, 0.0f);
	glUniform1f(shininess, 0.1f);

	// call parent render
    Object::Render();
}

/// <summary>
/// Clean all the data of the desert object
/// </summary>
void Desert::Cleanup()
{
	Object::Cleanup();
}

END_VISUALIZER_NAMESPACE