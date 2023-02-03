#pragma once

#include <object.hpp>

#define PALM_FILE_PATH "..\\..\\res\\palm.obj"
#define PALM_POSITIONS_FILE_PATH "..\\..\\res\\palmTransfo.txt"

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
    bool parseTranslations();

    unsigned int m_instanceCount;
    std::vector<glm::vec4> m_translations;
    GLuint m_SSBO;
};

END_VISUALIZER_NAMESPACE