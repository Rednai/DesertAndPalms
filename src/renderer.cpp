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
    {
        // Initialize scene objects
        m_objects.push_back(new Island());
    }

    {
        // Initialize UBO
        const size_t UBOSize = sizeof(glm::mat4);

        GL_CALL(glCreateBuffers, 1, &m_UBO);
        GL_CALL(glNamedBufferStorage, m_UBO, UBOSize, nullptr, GL_MAP_WRITE_BIT | GL_MAP_PERSISTENT_BIT);

        UBOData uboData;

        uboData.viewProjectionMatrix = m_Camera->GetProjectionMatrix();
        uboData.ambientColor         = glm::vec4(0.96f, 0.63f, 0.11f, 1.0f);
        uboData.diffuseColor         = glm::vec4(0.96f, 0.63f, 0.11f, 1.0f);
        uboData.specularColor        = glm::vec4(0.5f, 0.5f, 0.5f, 1.0f);
        uboData.data                 = glm::vec4(0.5f, 1.0f, 0.0f, 0.0f);
        uboData.lightDirection       = glm::vec4(0.3f, -1.0f, 0.3f, 0.0f);
        uboData.lightColor           = glm::vec4(1.0f, 1.0f, 1.0f, 1.0f);

        m_UBOData = (UBOData *)GL_CALL(glMapNamedBufferRange, m_UBO, 0, UBOSize, GL_MAP_WRITE_BIT | GL_MAP_PERSISTENT_BIT | GL_MAP_FLUSH_EXPLICIT_BIT);
        *m_UBOData = uboData;

        GL_CALL(glFlushMappedNamedBufferRange, m_UBO, 0, UBOSize);
    }

    // Initialize all objects
    for (Object* obj : m_objects)
        obj->Initialize();

    return true;
}

void Renderer::Render()
{
    GL_CALL(glClear, GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    GL_CALL(glBindBufferBase, GL_UNIFORM_BUFFER, 0, m_UBO);

    // Render all objects
    for (Object* obj : m_objects)
        obj->Render();

    GL_CALL(glBindBufferBase, GL_UNIFORM_BUFFER, 0, 0);
}

void Renderer::Cleanup()
{
    // Clean UBO
    m_UBOData = nullptr;
    GL_CALL(glUnmapNamedBuffer, m_UBO);
    GL_CALL(glDeleteBuffers, 1, &m_UBO);

    // Clean all objects
    for (Object* obj : m_objects) {
        obj->Cleanup();
        delete obj;
    }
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
