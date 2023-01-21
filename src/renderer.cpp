#include <GL/glew.h>

#pragma warning(push, 0)
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <glm/gtc/constants.hpp>
#pragma warning(pop, 0)

#include <glutils.hpp>
#include <camera.hpp>
#include <renderer.hpp>

BEGIN_VISUALIZER_NAMESPACE

bool Renderer::Initialize()
{
    // Initialize UBO
    {
        const size_t UBOSize = sizeof(glm::mat4);

        GL_CALL(glCreateBuffers, 1, &m_UBO);
        GL_CALL(glNamedBufferStorage, m_UBO, UBOSize, nullptr, GL_MAP_WRITE_BIT | GL_MAP_PERSISTENT_BIT);

        m_UBOData = (glm::mat4 *)GL_CALL(glMapNamedBufferRange, m_UBO, 0, UBOSize, GL_MAP_WRITE_BIT | GL_MAP_PERSISTENT_BIT | GL_MAP_FLUSH_EXPLICIT_BIT);
        *m_UBOData = m_Camera->GetProjectionMatrix();

        GL_CALL(glFlushMappedNamedBufferRange, m_UBO, 0, UBOSize);
    }

    island.Initialize();

    return true;
}

void Renderer::Render()
{
    GL_CALL(glClear, GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    GL_CALL(glBindBufferBase, GL_UNIFORM_BUFFER, 0, m_UBO);

    island.Render();

    GL_CALL(glBindBufferBase, GL_UNIFORM_BUFFER, 0, 0);
}

void Renderer::Cleanup()
{
    m_UBOData = nullptr;

    // Clean UBO
    GL_CALL(glUnmapNamedBuffer, m_UBO);
    GL_CALL(glDeleteBuffers, 1, &m_UBO);

    island.Cleanup();
}

void Renderer::UpdateViewport(uint32_t width, uint32_t height)
{
    m_ViewportWidth = width;
    m_ViewportHeight = height;

    glViewport(0, 0, m_ViewportWidth, m_ViewportHeight);
    m_Camera->ComputeProjection(m_ViewportWidth, m_ViewportHeight);

    std::memcpy(m_UBOData, glm::value_ptr(m_Camera->GetViewProjectionMatrix()), sizeof(glm::mat4));
    GL_CALL(glFlushMappedNamedBufferRange, m_UBO, 0, sizeof(glm::mat4));
}

void Renderer::UpdateCamera()
{
    std::memcpy(m_UBOData, glm::value_ptr(m_Camera->GetViewProjectionMatrix()), sizeof(glm::mat4));
    GL_CALL(glFlushMappedNamedBufferRange, m_UBO, 0, sizeof(glm::mat4));
}

END_VISUALIZER_NAMESPACE
