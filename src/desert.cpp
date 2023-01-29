#include <desert.hpp>
#include <glutils.hpp>

BEGIN_VISUALIZER_NAMESPACE

bool Desert::Initialize()
{
	m_objPath = DESERT_FILE_PATH;

	if (!Object::Initialize()) return false;

	if (!CreateProgram(m_ShaderProgram, "../../src/shaders/desert.vert", "../../src/shaders/phong.frag")) return false;

	return true;
}

void Desert::Render()
{
	GL_CALL(glUseProgram, m_ShaderProgram);

	GLint ambientColor	= glGetUniformLocation(m_ShaderProgram, "ambientColor");
	GLint diffuseColor	= glGetUniformLocation(m_ShaderProgram, "diffuseColor");
	GLint specularColor = glGetUniformLocation(m_ShaderProgram, "specularColor");
	GLint shininess		= glGetUniformLocation(m_ShaderProgram, "shininess");
	GLint irradiPerp	= glGetUniformLocation(m_ShaderProgram, "irradiPerp");

	glUniform4f(ambientColor, 0.20f, 0.09f, 0.0f, 1.0f);
	glUniform4f(diffuseColor, 0.87f, 0.86f, 0.67f, 1.0f);
	glUniform4f(specularColor, 0.0f, 0.0f, 0.0f, 0.0f);
	glUniform1f(shininess, 1.0f);
	glUniform1f(irradiPerp, 0.5f);

    Object::Render();
}

void Desert::Cleanup()
{
	Object::Cleanup();
}

END_VISUALIZER_NAMESPACE