#pragma once
#include <glm/glm.hpp>
#include "HorrorMode.h"

using namespace glm;

class Player;
class Shader;
struct GLFWwindow;

class Lighting
{
    struct Intensity {
        int level = 2;
        bool held = false;
        bool cycleOnPress(bool down);
        float multiplier() const;
    };
    struct DirectionalLight {
        vec3 direction{-0.4f, -1.0f, -0.3f};
        vec3 color{0.55f, 0.70f, 1.0f};
        Intensity intensity;
    } moon;
    struct PointLight {
        vec3 position{};
        vec3 color{1.0f, 0.72f, 0.42f};
        Intensity intensity;
    } lamp;
    struct SpotLight {
        vec3 position{};
        vec3 direction{0, 0, -1};
        vec3 color{0.88f, 0.94f, 1.0f};
        Intensity intensity;
    } flashlight;

public:
    bool handleInput(GLFWwindow* window);
    void update(const Player& player, vec3 lampPosition, float lampEffect, float effectTime,
                const HorrorMode& horror);
    void apply(const Shader& shader, vec3 viewerPosition) const;
};
