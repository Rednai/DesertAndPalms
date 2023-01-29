#pragma warning(push, 0)
#include <glm/gtx/transform.hpp>
#pragma warning(pop, 0)

#include <palm.hpp>
#include <glutils.hpp>

BEGIN_VISUALIZER_NAMESPACE

bool Palm::Initialize()
{
	m_objPath = PALM_FILE_PATH;

	if (!Object::Initialize()) return false;

	parseTransforms();

	GL_CALL(glCreateBuffers, 1, &m_SSBO);
	GL_CALL(glNamedBufferStorage, m_SSBO, m_instanceCount * sizeof(glm::vec4), m_translations.data(), 0);

	if (!CreateProgram(m_ShaderProgram, "../../src/shaders/palm.vert", "../../src/shaders/phong.frag")) return false;

	return true;
}

void Palm::Render()
{
	GL_CALL(glUseProgram, m_ShaderProgram);

	GLint ambientColor	= glGetUniformLocation(m_ShaderProgram, "ambientColor");
	GLint diffuseColor	= glGetUniformLocation(m_ShaderProgram, "diffuseColor");
	GLint specularColor = glGetUniformLocation(m_ShaderProgram, "specularColor");
	GLint shininess		= glGetUniformLocation(m_ShaderProgram, "shininess");
	GLint irradiPerp	= glGetUniformLocation(m_ShaderProgram, "irradiPerp");

	glUniform4f(ambientColor, 0.53f, 0.77f, 0.34f, 1.0f);
	glUniform4f(diffuseColor, 0.53f, 0.77f, 0.34f, 1.0f);
	glUniform4f(specularColor, 0.5f, 0.5f, 0.5f, 1.0f);
	glUniform1f(shininess, 0.5f);
	glUniform1f(irradiPerp, 0.5f);

	GL_CALL(glBindVertexArray, m_VAO);

	GL_CALL(glBindBufferBase, GL_SHADER_STORAGE_BUFFER, 1, m_SSBO);

	GL_CALL(glDrawElementsInstanced, GL_TRIANGLES, m_IndexCount, GL_UNSIGNED_INT, nullptr, m_instanceCount);

	GL_CALL(glBindBufferBase, GL_SHADER_STORAGE_BUFFER, 1, 0);

	GL_CALL(glBindVertexArray, 0);
}

void Palm::Cleanup()
{
	GL_CALL(glDeleteBuffers, 1, &m_SSBO);

	Object::Cleanup();
}

bool Palm::parseTransforms()
{
	std::ifstream file;
	std::string line;
	std::vector<std::string> numbers;

	file.open(PALM_POSITIONS_FILE_PATH);

	if (!file.is_open()) {
		std::cerr << "Unable to open palm positions file." << std::endl;
		return false;
	}

	std::getline(file, line);
	m_instanceCount = std::stoi(line);

	for (unsigned int i = 0; i < m_instanceCount; i++) {
		std::getline(file, line);
		size_t pos = 0;

		while ((pos = line.find_first_of(" ")) != std::string::npos) {
			numbers.push_back(line.substr(0, pos));
			line.erase(0, pos + 1);
		}

		m_translations.push_back(glm::vec4(
			std::stof(numbers[0]),
			std::stof(numbers[1]),
			std::stof(numbers[2]),
			std::stof(numbers[3])
		));

		numbers.clear();
	}

	return true;
}

END_VISUALIZER_NAMESPACE
