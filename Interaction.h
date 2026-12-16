#pragma once
#include "NearestInteraction.h"
#include <glm/gtc/matrix_transform.hpp>

using namespace glm;
struct Interaction {
    int active = -1;
    bool started = false;
    float elapsed = 0;
    float facing = 0;
    vec3 cameraEye{}, focus{};
    const char* prompt = nullptr;

    void update(const std::vector<InteractionTarget>& targets, bool pressed, vec3 eye, vec3 forward,
                float deltaTime)
    {
        prompt = nullptr;
        started = false;
        if (active >= 0) {
            elapsed += deltaTime;
            if (elapsed < 3.0f) return;
            active = -1;
        }

        int nearest = findNearestTarget(targets, eye, forward);
        if (nearest < 0) return;
        const InteractionTarget& target = targets[nearest];
        prompt = target.label;
        focus = target.point;
        cameraEye = focus + target.cameraOffset;
        if (pressed) {
            started = true;
            active = target.id;
            elapsed = 0;
            vec3 delta = eye - focus;
            facing = degrees(std::atan2(delta.x, delta.z));
        }
    }
    float amount(int id) const
    {
        if (active != id) return 0;
        if (elapsed < 0.8f) return smoothstep(0.0f, 0.8f, elapsed);
        if (elapsed <= 2.0f) return 1.0f;
        return 1.0f - smoothstep(2.0f, 3.0f, elapsed);
    }
};
inline mat4 pivotTurn(mat4 frame, vec3 pivot, float angleDegrees, vec3 axis)
{
    mat4 result = translate(frame, pivot);
    result = rotate(result, radians(angleDegrees), axis);
    return translate(result, -pivot);
}
