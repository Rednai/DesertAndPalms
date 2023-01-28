#pragma once

#include <GL/glew.h>
#include <object.hpp>

#define PALM_FILE_PATH "..\\..\\res\\palm.obj"

BEGIN_VISUALIZER_NAMESPACE

class Palm : public Object
{
public:
    Palm() {}
    ~Palm() = default;

    bool Initialize();
    void Render();
    void Cleanup();

private:
    GLuint m_VAO, m_VBO, m_IBO, m_ShaderProgram;
    uint32_t m_VertexCount, m_IndexCount;
};

END_VISUALIZER_NAMESPACE