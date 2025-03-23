#pragma once

#include <glm/glm.hpp>

namespace RMEngine
{
    struct PointLight
    {
        glm::vec3 position;
        glm::vec3 color;
        glm::vec3 intensity;
    };
    
    struct DirectionalLight
    {
        glm::vec3 direction;
        glm::vec3 color;
        glm::vec3 intensity;
    };

    // TODO: spot light

} // namespace RMEngine
