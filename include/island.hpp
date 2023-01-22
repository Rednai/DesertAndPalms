#pragma once

#include <GL/glew.h>
#include <object.hpp>

#define ISLAND_FILE_PATH "..\\..\\res\\desert.obj"

BEGIN_VISUALIZER_NAMESPACE

class Island : public Object
{
public:
    Island() {}
    ~Island() = default;

    bool Initialize();
    void Render();
    void Cleanup();

private:
    GLuint m_VAO, m_VBO, m_IBO, m_ShaderProgram;
    uint32_t m_VertexCount, m_IndexCount;
};

END_VISUALIZER_NAMESPACE