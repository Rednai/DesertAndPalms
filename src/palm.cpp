#pragma warning(push, 0)
#include <glm/gtx/transform.hpp>
#pragma warning(pop, 0)

#include <palm.hpp>
#include <glutils.hpp>

BEGIN_VISUALIZER_NAMESPACE

/// <summary>
/// Initialize palm object
/// </summary>
/// <returns>True if succeded, false otherwise.</returns>
bool Palm::Initialize()
{
	// Set object file path
	m_objPath = PALM_FILE_PATH;

	// Call parent initialize
	if (!Object::Initialize()) return false;

	// Parse all palm translations in the config file
	if (!parseTranslations()) return false;

	// Create an SSBO to store all the palm translations
	GL_CALL(glCreateBuffers, 1, &m_SSBO);
	GL_CALL(glNamedBufferStorage, m_SSBO, m_instanceCount * sizeof(glm::vec4), m_translations.data(), 0);

	// Create and compile object shader
	if (!CreateProgram(m_ShaderProgram, "../../src/shaders/palm.vert", "../../src/shaders/palm.frag")) return false;

	return true;
}

/// <summary>
/// Render palms object
/// </summary>
void Palm::Render()
{
	// Use the object program and set all uniform values
	GL_CALL(glUseProgram, m_ShaderProgram);

	GLint ambientColorTrunk = glGetUniformLocation(m_ShaderProgram, "ambientColorTrunk");
	GLint diffuseColorTrunk = glGetUniformLocation(m_ShaderProgram, "diffuseColorTrunk");
	GLint ambientColorLeaf = glGetUniformLocation(m_ShaderProgram, "ambientColorLeaf");
	GLint diffuseColorLeaf = glGetUniformLocation(m_ShaderProgram, "diffuseColorLeaf");
	GLint specularColor = glGetUniformLocation(m_ShaderProgram, "specularColor");
	GLint shininess		= glGetUniformLocation(m_ShaderProgram, "shininess");

	glUniform4f(ambientColorTrunk, 0.149f, 0.121f, 0.094f, 1.0f);
	glUniform4f(diffuseColorTrunk, 0.309f, 0.231f, 0.192f, 1.0f);
	glUniform4f(ambientColorLeaf, 0.121f, 0.301f, 0.125f, 1.0f);
	glUniform4f(diffuseColorLeaf, 0.345f, 0.521f, 0.388f, 1.0f);
	glUniform4f(specularColor, 0.0f, 0.0f, 0.0f, 0.0f);
	glUniform1f(shininess, 0.1f);

	// Bind VAO stored in parent object
	GL_CALL(glBindVertexArray, m_VAO);

	// Bind SSBO
	GL_CALL(glBindBufferBase, GL_SHADER_STORAGE_BUFFER, 1, m_SSBO);

	// Draw all the palms
	GL_CALL(glDrawElementsInstanced, GL_TRIANGLES, m_IndexCount, GL_UNSIGNED_INT, nullptr, m_instanceCount);

	// Unbind buffers
	GL_CALL(glBindBufferBase, GL_SHADER_STORAGE_BUFFER, 1, 0);

	GL_CALL(glBindVertexArray, 0);
}

/// <summary>
/// Clean all the data of the desert object
/// </summary>
void Palm::Cleanup()
{
	// Delete SSBO buffer
	GL_CALL(glDeleteBuffers, 1, &m_SSBO);

	Object::Cleanup();
}

/// <summary>
/// Parse all the palms translations in the config file
/// </summary>
/// <returns>True if succeded, false otherwise.</returns>
bool Palm::parseTranslations()
{
	std::ifstream file;
	std::string line;
	std::vector<std::string> numbers;

	// Open config file
	file.open(PALM_POSITIONS_FILE_PATH);

	if (!file.is_open()) {
		std::cerr << "Unable to open palm positions file." << std::endl;
		return false;
	}

	// Get row count on the first line
	std::getline(file, line);
	m_instanceCount = std::stoi(line);

	// Loop on all lines and parse translations
	for (unsigned int i = 0; i < m_instanceCount; i++) {
		std::getline(file, line);
		size_t pos = 0;

		while ((pos = line.find_first_of(" ")) != std::string::npos) {
			numbers.push_back(line.substr(0, pos));
			line.erase(0, pos + 1);
		}

		// Add the new translation to the list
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
