#pragma warning(push, 0)
#include <glm/glm.hpp>
#include <objLoader.hpp>
#pragma warning(pop, 0)

#include <island.hpp>
#include <glutils.hpp>

BEGIN_VISUALIZER_NAMESPACE

bool Island::Initialize()
{
	// Load island object
	objl::Loader file;
	if (file.LoadFile(ISLAND_FILE_PATH))
		std::cout << "Load" << std::endl;
	else
		std::cout << "unload" << std::endl;

	struct vertexData {
		glm::vec3 position;
		glm::vec3 normal;
	};

	{
		// Initialize VBO
		m_VertexCount = static_cast<uint32_t>(file.LoadedVertices.size());
		std::vector<vertexData> vertex(m_VertexCount);
		
		for (unsigned int i = 0; i < m_VertexCount; i++) {
			vertex[i].position = glm::vec3(file.LoadedVertices[i].Position.X, file.LoadedVertices[i].Position.Y, file.LoadedVertices[i].Position.Z);
			vertex[i].normal   = glm::vec3(file.LoadedVertices[i].Normal.X, file.LoadedVertices[i].Normal.Y, file.LoadedVertices[i].Normal.Z);
		}

		GL_CALL(glCreateBuffers, 1, &m_VBO);
		GL_CALL(glNamedBufferStorage, m_VBO, sizeof(vertexData) * m_VertexCount, vertex.data(), 0);
	}

	{
		// Initialize IBO
		m_IndexCount = static_cast<uint32_t>(file.LoadedIndices.size());

		GL_CALL(glCreateBuffers, 1, &m_IBO);
		GL_CALL(glNamedBufferStorage, m_IBO, sizeof(unsigned int) * m_IndexCount, file.LoadedIndices.data(), 0);
	}

	{
		// Initialize VAO
		GL_CALL(glCreateVertexArrays, 1, &m_VAO);
		GL_CALL(glVertexArrayElementBuffer, m_VAO, m_IBO);
		GL_CALL(glVertexArrayVertexBuffer, m_VAO, 0, m_VBO, 0, sizeof(vertexData));
		GL_CALL(glEnableVertexArrayAttrib, m_VAO, 0);
		GL_CALL(glEnableVertexArrayAttrib, m_VAO, 1);
		GL_CALL(glVertexArrayAttribBinding, m_VAO, 0, 0);
		GL_CALL(glVertexArrayAttribBinding, m_VAO, 1, 0);
		GL_CALL(glVertexArrayAttribFormat, m_VAO, 0, 3, GL_FLOAT, GL_FALSE, 0);
		GL_CALL(glVertexArrayAttribFormat, m_VAO, 1, 3, GL_FLOAT, sizeof(glm::vec3), 0);
	}

	if (!CreateProgram(m_ShaderProgram, "../../src/shaders/phong.vert", "../../src/shaders/phong.frag")) return false;

	return true;
}

void Island::Render()
{
	GL_CALL(glBindVertexArray, m_VAO);

    GL_CALL(glUseProgram, m_ShaderProgram);

	GL_CALL(glDrawElements, GL_TRIANGLES, m_IndexCount, GL_UNSIGNED_INT, nullptr);

	GL_CALL(glBindVertexArray, 0);
}

void Island::Cleanup()
{
    // Destroy all the buffers
    GL_CALL(glDeleteVertexArrays, 1, &m_VAO);

    GL_CALL(glDeleteProgram, m_ShaderProgram);

    GL_CALL(glDeleteBuffers, 1, &m_VBO);
    GL_CALL(glDeleteBuffers, 1, &m_IBO);
}

END_VISUALIZER_NAMESPACE