#pragma once

#include <GL/glew.h>
#include <uboData.hpp>

BEGIN_VISUALIZER_NAMESPACE

class Object {
public:
    virtual ~Object() {}

    virtual bool Initialize();
    virtual void Render();
    virtual void Cleanup();

protected:
    std::string m_objPath;
    GLuint m_VAO, m_VBO, m_IBO, m_ShaderProgram;
    uint32_t m_VertexCount, m_IndexCount;
};

END_VISUALIZER_NAMESPACE