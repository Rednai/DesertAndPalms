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
    Skybox(const std::shared_ptr<Camera>& camera) : m_Camera(camera) {}
    ~Skybox() = default;

    bool Initialize();
    void Render();
    void Cleanup();

private:
    unsigned int LoadCubemap(std::vector<std::string> faces);

    unsigned int m_skyboxVAO, m_skyboxVBO;
    unsigned int m_cubemapTexture;
    std::shared_ptr<Camera> m_Camera; 
};

END_VISUALIZER_NAMESPACE