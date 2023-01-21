#pragma warning(push, 0)
#include <glm/glm.hpp>
#include <objLoader.hpp>
#pragma warning(pop, 0)

#include <island.hpp>
#include <glutils.hpp>

BEGIN_VISUALIZER_NAMESPACE

bool Island::Initialize()
{
	// Load island.obj file
	objl::Loader file;
    std::cout << "Loading file" << std::endl;
	file.LoadFile(ISLAND_FILE_PATH);
    std::cout << "File loaded" << std::endl;

	{
		std::vector<glm::vec3> vertex;
		
		for (auto it = file.LoadedVertices.begin(); it != file.LoadedVertices.end(); it++)
			vertex.push_back(glm::vec3(it->Position.X, it->Position.Y, it->Position.Z));

		// Init VBO
		m_VertexCount = static_cast<uint32_t>(vertex.size());

		GL_CALL(glCreateBuffers, 1, &m_VBO);
		GL_CALL(glNamedBufferStorage, m_VBO, sizeof(glm::vec3) * m_VertexCount, vertex.data(), 0);
	}

	{
		// Init IBO
		m_IndexCount = static_cast<uint32_t>(file.LoadedIndices.size());

		GL_CALL(glCreateBuffers, 1, &m_IBO);
		GL_CALL(glNamedBufferStorage, m_IBO, sizeof(unsigned int) * m_IndexCount, file.LoadedIndices.data(), 0);
	}

	{
		// Init VAO
		GL_CALL(glCreateVertexArrays, 1, &m_VAO);
		GL_CALL(glVertexArrayElementBuffer, m_VAO, m_IBO);
		GL_CALL(glVertexArrayVertexBuffer, m_VAO, 0, m_VBO, 0, sizeof(glm::vec3));
		GL_CALL(glEnableVertexArrayAttrib, m_VAO, 0);
		GL_CALL(glVertexArrayAttribBinding, m_VAO, 0, 0);
		GL_CALL(glVertexArrayAttribFormat, m_VAO, 0, 3, GL_FLOAT, GL_FALSE, 0);
	}

    if (!CreateProgram()) return false;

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

bool Island::CreateProgram(void)
{
    m_ShaderProgram = GL_CALL(glCreateProgram);

    GLuint vertexShader = GL_CALL(glCreateShader, GL_VERTEX_SHADER);
    GLuint fragmentShader = GL_CALL(glCreateShader, GL_FRAGMENT_SHADER);;

    if (!CompileVertexShader(vertexShader, GL_VERTEX_SHADER, "../../src/shaders/phong.vert")
        || !CompileVertexShader(fragmentShader, GL_FRAGMENT_SHADER, "../../src/shaders/phong.frag")
        || !LinkShaderProgram(vertexShader, fragmentShader))
        return false;

    GL_CALL(glDeleteShader, vertexShader);
    GL_CALL(glDeleteShader, fragmentShader);

    return true;
}

bool Island::LinkShaderProgram(const GLuint& vertexShader, const GLuint& fragmentShader)
{
    GL_CALL(glAttachShader, m_ShaderProgram, vertexShader);
    GL_CALL(glAttachShader, m_ShaderProgram, fragmentShader);
    GL_CALL(glLinkProgram, m_ShaderProgram);

    GLint linkError = 0;
    GL_CALL(glGetProgramiv, m_ShaderProgram, GL_LINK_STATUS, &linkError);
    if (linkError == GL_FALSE)
    {
        GLint logLength = 0;
        GL_CALL(glGetProgramiv, m_ShaderProgram, GL_INFO_LOG_LENGTH, &logLength);

        std::vector<GLchar> infoLog(logLength);
        GL_CALL(glGetProgramInfoLog, m_ShaderProgram, logLength, &logLength, &infoLog[0]);

        std::cerr << std::string(infoLog.begin(), infoLog.end());
        return false;
    }

    GL_CALL(glDetachShader, m_ShaderProgram, vertexShader);
    GL_CALL(glDetachShader, m_ShaderProgram, fragmentShader);

    return true;
}

bool Island::CompileVertexShader(GLuint& shader, const int shaderType, const std::string& sourcePath)
{
    // Shaders
    std::string fileContent = ReadFromFile(sourcePath);
    const GLchar* source = fileContent.c_str();
    shader = GL_CALL(glCreateShader, shaderType);

    GL_CALL(glShaderSource, shader, 1, &source, 0);

    GL_CALL(glCompileShader, shader);

    GLint compileError = 0;
    GL_CALL(glGetShaderiv, shader, GL_COMPILE_STATUS, &compileError);
    if (compileError == GL_FALSE)
    {
        GLint logLength = 0;
        GL_CALL(glGetShaderiv, shader, GL_INFO_LOG_LENGTH, &logLength);

        std::vector<GLchar> infoLog(logLength);
        GL_CALL(glGetShaderInfoLog, shader, logLength, &logLength, &infoLog[0]);

        std::cerr << std::string(infoLog.begin(), infoLog.end());
        return false;
    }

    return true;
}

const std::string Island::ReadFromFile(const std::string& pathToFile)
{
    std::string content;
    std::ifstream fileStream(pathToFile, std::ios::in);

    if (!fileStream.is_open()) {
        std::cerr << "Can't open file." << std::endl;
        return "";
    }

    std::string line = "";
    while (!fileStream.eof()) {
        std::getline(fileStream, line);
        content.append(line + "\n");
    }

    fileStream.close();
    return content;
}

END_VISUALIZER_NAMESPACE