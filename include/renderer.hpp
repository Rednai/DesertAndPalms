#pragma once

#include <uboData.hpp>
#include <object.hpp>
#include <stb_image.h>

BEGIN_VISUALIZER_NAMESPACE

class Camera;

class Renderer
{
public:
    Renderer(uint32_t width, uint32_t height, const std::shared_ptr<Camera>& camera)
        : m_ViewportWidth(width)
        , m_ViewportHeight(height)
        , m_Camera(camera)
    {}

    Renderer() = delete;
    ~Renderer() = default;
    Renderer(const Renderer&) = delete;
    Renderer(Renderer&&) = delete;

    Renderer& operator=(const Renderer&) = delete;
    Renderer& operator=(Renderer&&) = delete;

    bool Initialize();
    void SetupSkyBox();
    void LoadShader();
    void LoadSkyBoxShader();
    void Render();
    void Cleanup();
    unsigned int loadCubemap(std::vector<std::string> faces);

    void UpdateViewport(uint32_t width, uint32_t height);
    void UpdateCamera();

private:
    GLuint m_UBO;

    UBOData* m_UBOData;

    std::shared_ptr<Camera> m_Camera;
    uint32_t m_ViewportWidth, m_ViewportHeight;
    std::vector<Object *> m_objects;

    unsigned int cubeVAO, cubeVBO;
    unsigned int skyboxVAO, skyboxVBO;
    unsigned int cubemapTexture;
};

END_VISUALIZER_NAMESPACE