#pragma once

#include "camera.h"
#include "HorrorMode.h"
#include "model.h"
#include "RoomLayout.h"

using namespace glm;

class Player;
struct GLFWwindow;

class Views
{
    Camera firstPersonCamera;
    Camera thirdPersonCamera;
    Camera topCamera;
    Camera frontCamera;
    Camera sideCamera;

    static constexpr int perspectiveButton = 3;
    int viewButton = perspectiveButton;
    bool thirdPerson = true;
    bool keyHeld[4] = {};

    int framebufferWidth = 0;
    int framebufferHeight = 0;
    int barWidth = 0;
    int barHeight = 0;
    int barLeft = 0;

    Model buttons;
    Shader buttonShader;

    void select(int index);
    const Camera& activeCamera() const;

public:
    explicit Views(const RoomLayout& room);

    void enterRoom(const RoomLayout& room);
    bool setFramebufferSize(int width, int height);
    void handleInput(GLFWwindow* window);
    bool handleClick(GLFWwindow* window, double x, double y);
    void handleScroll(float offset);
    void update(const Player& player, const RoomLayout& room);

    vec3 eyePosition() const { return activeCamera().Position; }
    bool isOverview() const { return viewButton != perspectiveButton; }
    bool showsPlayer() const { return isOverview() || thirdPerson; }
    void applyCamera(Shader& shader, const HorrorMode& horror) const;
    void applyCloseUp(Shader& shader, vec3 eye, vec3 focus, const HorrorMode& horror) const;
    void drawButtons();
};
