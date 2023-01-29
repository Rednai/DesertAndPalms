#pragma once

#pragma warning(push, 0)
#include <glm/glm.hpp>
#pragma warning(pop, 0)

BEGIN_VISUALIZER_NAMESPACE

struct UBOData
{
    glm::mat4 viewProjectionMatrix;
    glm::vec4 lightDirection;
    glm::vec4 lightColor;
};

END_VISUALIZER_NAMESPACE