#ifndef RENDERER_HPP
#define RENDERER_HPP

#include <island.hpp>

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
    void Render();
    void Cleanup();

    void UpdateViewport(uint32_t width, uint32_t height);
    void UpdateCamera();

private:
    struct UBOData
    {
        glm::mat4 viewProjectionMatrix;
        glm::vec4 ambientColor;
        glm::vec4 diffuseColor;
        glm::vec4 specularColor;
        glm::vec4 data; // shininess, irradiPerp
        glm::vec4 lightDirection;
        glm::vec4 lightColor;
    };

    GLuint m_UBO;

    UBOData* m_UBOData;

    std::shared_ptr<Camera> m_Camera;
    uint32_t m_ViewportWidth, m_ViewportHeight;

    std::vector<Object *> m_objects;
};

END_VISUALIZER_NAMESPACE

#endif // !RENDERER_HPP
