#pragma warning(push, 0)
#include <glm/glm.hpp>
#include <GL/glew.h>
#pragma warning(pop, 0)

#include <glutils.hpp>
#include <camera.hpp>
#include <renderer.hpp>
#include <desert.hpp>
#include <palm.hpp>
#include <skybox.hpp>

BEGIN_VISUALIZER_NAMESPACE

bool Renderer::Initialize()
{
    {
        // Initialize scene objects
        m_objects.push_back(new Desert());
        m_objects.push_back(new Palm());
        m_objects.push_back(new Skybox(m_Camera));
    }

    {
        // Initialize UBO
        const size_t UBOSize = sizeof(UBOData);

        GL_CALL(glCreateBuffers, 1, &m_UBO);
        GL_CALL(glNamedBufferStorage, m_UBO, UBOSize, nullptr, GL_MAP_WRITE_BIT | GL_MAP_PERSISTENT_BIT);

        UBOData uboData;

        uboData.viewProjectionMatrix = m_Camera->GetViewProjectionMatrix();
        uboData.lightDirection       = glm::vec4(0.0f, -1.0f, 0.0f, 0.0f);
        uboData.lightColor           = glm::vec4(1.0f, 1.0f, 1.0f, 1.0f);

        m_UBOData = (UBOData *)GL_CALL(glMapNamedBufferRange, m_UBO, 0, UBOSize, GL_MAP_WRITE_BIT | GL_MAP_PERSISTENT_BIT | GL_MAP_FLUSH_EXPLICIT_BIT);
        *m_UBOData = uboData;

        GL_CALL(glFlushMappedNamedBufferRange, m_UBO, 0, UBOSize);
    }

    // Disable cullface
    GL_CALL(glDisable, GL_CULL_FACE);

    {
        std::cout << "Initialization of objects..." << std::endl;

        // Initialize all objects
        for (Object* obj : m_objects)
            if (!obj->Initialize()) {
                std::cerr << "Couldn't initialize an object." << std::endl;
                return false;
            }

        std::cout << "Initialization of objects completed." << std::endl;
    }

    return true;
}

void Renderer::Render()
{
    // Clear color and depth buffer
    GL_CALL(glClear, GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    // Bind UBO
    GL_CALL(glBindBufferBase, GL_UNIFORM_BUFFER, 0, m_UBO);

    // Render all objects
    for (Object* obj : m_objects) 
        obj->Render();

    // Unbind UBO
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

void Renderer::UpdateViewport(uint32_t widthTmp, uint32_t heightTmp)
{
    m_ViewportWidth = widthTmp;
    m_ViewportHeight = heightTmp;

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
