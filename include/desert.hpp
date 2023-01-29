#pragma once

#include <object.hpp>

#define DESERT_FILE_PATH "..\\..\\res\\desert.obj"

BEGIN_VISUALIZER_NAMESPACE

class Desert : public Object
{
public:
    Desert() {}
    ~Desert() = default;

    bool Initialize();
    void Render();
    void Cleanup();
};

END_VISUALIZER_NAMESPACE