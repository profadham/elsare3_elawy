#pragma once
#include <glm/glm.hpp>
#include <cmath>
#include <limits>
#include <vector>

using namespace glm;

struct InteractionTarget {
    int id;
    const char* label;
    vec3 point;
    vec3 cameraOffset;
    float reach;
    float angleDegrees;
};

inline int findNearestTarget(const std::vector<InteractionTarget>& targets, vec3 eye, vec3 forward)
{
    int nearest = -1;
    float nearestDistance = std::numeric_limits<float>::max();
    for (int i = 0; i < static_cast<int>(targets.size()); ++i) {
        const InteractionTarget& target = targets[i];
        vec3 delta = target.point - eye;
        float masafa = length(delta);
        if (masafa < 0.0001f || masafa > target.reach || masafa >= nearestDistance) continue;
        vec3 directionToTarget = delta / masafa;
        float minimumDot = std::cos(radians(target.angleDegrees));
        if (dot(directionToTarget, forward) < minimumDot) continue;
        nearest = i;
        nearestDistance = masafa;
    }
    return nearest;
}
