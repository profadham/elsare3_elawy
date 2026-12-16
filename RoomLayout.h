#pragma once

#include <glm/glm.hpp>
using namespace glm;

struct RoomLayout {
    vec3 position, size;

    void keepInsideWalls(vec3& point, float margin) const
    {
        vec3 halfSize = size * 0.5f;
        point.x = glm::clamp(point.x, position.x - halfSize.x + margin, position.x + halfSize.x - margin);
        point.z = glm::clamp(point.z, position.z - halfSize.z + margin, position.z + halfSize.z - margin);
    }
};
