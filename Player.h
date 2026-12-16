#pragma once

#include "Object.h"
#include "RoomLayout.h"

#include <string>
#include <vector>

using namespace glm;

struct GLFWwindow;

class Player
{
    vec3 position;
    vec3 forward{0.0f, 0.0f, -1.0f};
    float yaw = -90.0f;
    float pitch = 0.0f;
    bool mouseLooking = false;
    double lastMouseX = 0.0;
    double lastMouseY = 0.0;

    Object idlePose;
    std::vector<Object> walkingPoses;
    int walkingFrame = -1;
    float walkPhase = 0.0f;
    float modelYaw = 180.0f;

    void handleInput(GLFWwindow* window, float deltaTime);
    void turn(float yawChange, float pitchChange);

public:
    Player(const std::string& modelFolder, vec3 spawn);

    void respawn(vec3 spawn);
    bool update(GLFWwindow* window, float deltaTime, const RoomLayout& room);
    void draw(Shader& shader);

    void beginMouseLook(double x, double y);
    void endMouseLook();
    void handleMouseMove(double x, double y);

    vec3 eyePosition() const;
    vec3 lookDirection() const { return forward; }
};
