#pragma once

#include <GL/glew.h>
#include <stb_image.h>
#include <camera.hpp>
#include <object.hpp>
#include <filesystem>

BEGIN_VISUALIZER_NAMESPACE

class Skybox : public Object
{
public:
    Skybox() {}
    Skybox(const std::shared_ptr<Camera>& camera)
        : m_Camera(camera)
    {}
    ~Skybox() = default;

    bool Initialize();
    void Render();
    void Cleanup();
   unsigned int loadCubemap(std::vector<std::string> faces);
    void LoadSkyBoxShader();
    void LoadShader();
    unsigned int cubeVAO, cubeVBO;
    unsigned int skyboxVAO, skyboxVBO;
    unsigned int cubemapTexture;
    std::shared_ptr<Camera> m_Camera; 

};

END_VISUALIZER_NAMESPACE