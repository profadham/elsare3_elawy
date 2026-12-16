#include "Lighting.h"
#include "Player.h"
#include "shader.h"
#include <GLFW/glfw3.h>
#include <cmath>

using namespace glm;

bool Lighting::Intensity::cycleOnPress(bool down)
{
    bool changed = down && !held;
    if (changed) level = (level + 1) % 3;
    held = down;
    return changed;
}

float Lighting::Intensity::multiplier() const
{
    const float levels[] = {0.0f, 0.35f, 1.0f};
    return levels[level];
}

bool Lighting::handleInput(GLFWwindow* window)
{
    bool moonChanged = moon.intensity.cycleOnPress(glfwGetKey(window, GLFW_KEY_J) == GLFW_PRESS);
    bool lampChanged = lamp.intensity.cycleOnPress(glfwGetKey(window, GLFW_KEY_K) == GLFW_PRESS);
    bool flashlightChanged = flashlight.intensity.cycleOnPress(glfwGetKey(window, GLFW_KEY_L) == GLFW_PRESS);
    return moonChanged || lampChanged || flashlightChanged;
}

void Lighting::update(const Player& player, vec3 lampPosition, float lampEffect, float effectTime,
                      const HorrorMode& horror)
{
    flashlight.position = player.eyePosition();
    flashlight.direction = player.lookDirection();
    lamp.position = lampPosition;
    const vec3 warm(1.0f, 0.72f, 0.42f);
    const vec3 red(1.0f, 0.025f, 0.01f);
    lamp.color = mix(warm, red, lampEffect);
    lamp.color *= lamp.intensity.multiplier();
    moon.color = vec3(0.55f, 0.70f, 1.0f);
    if (horror.active) {
        moon.color *= 0.45f;
        float flicker = 0.55f + 0.30f * std::sin(6.0f * horror.time);
        flicker += 0.15f * std::sin(17.0f * horror.time);
        lamp.color = mix(red, lamp.color, 0.35f) * flicker;
    }
    if (lampEffect > 0 && effectTime < 0.8f) lamp.color *= 0.58f + 0.42f * std::cos(38.0f * effectTime);
}

void Lighting::apply(const Shader& shader, vec3 viewerPosition) const
{
    shader.setVec3("viewerPosition", viewerPosition);
    shader.setVec3("moonDirection", moon.direction);
    shader.setVec3("moonColor", moon.color * (0.75f * moon.intensity.multiplier()));
    shader.setVec3("lampPosition", lamp.position);
    shader.setVec3("lampColor", lamp.color * 2.4f);
    shader.setVec3("flashPosition", flashlight.position);
    shader.setVec3("flashDirection", flashlight.direction);
    shader.setVec3("flashColor", flashlight.color * (2.0f * flashlight.intensity.multiplier()));
    shader.setFloat("innerCone", std::cos(radians(13.0f)));
    shader.setFloat("outerCone", std::cos(radians(21.0f)));
}
