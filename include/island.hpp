#pragma once

#include <GL/glew.h>

#define ISLAND_FILE_PATH "..\\..\\res\\desert.obj"

BEGIN_VISUALIZER_NAMESPACE

class Island
{
public:
    Island() {}
    ~Island() = default;

    bool Initialize();
    void Render();
    void Cleanup();

private:
    GLuint m_VAO, m_VBO, m_IBO, m_SSBOs;
    GLuint m_ShaderProgram;
    uint32_t m_VertexCount;
    uint32_t m_IndexCount;

    bool CreateProgram();
    bool LinkShaderProgram(const GLuint& vertexShader, const GLuint& fragmentShader);
    bool CompileVertexShader(GLuint& shader, const int shaderType, const std::string& sourcePath);
    const std::string ReadFromFile(const std::string& pathToFile);
};

END_VISUALIZER_NAMESPACE