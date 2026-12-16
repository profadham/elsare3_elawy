#include "Player.h"

#include <GLFW/glfw3.h>
#include <cmath>

using namespace glm;

Player::Player(const std::string& modelFolder, vec3 spawn)
    : position(spawn), idlePose(modelFolder + "idle.obj", vec3(0.0f))
{
    const int walkFrameCount = 16;
    walkingPoses.reserve(walkFrameCount);
    for (int i = 0; i < walkFrameCount; ++i)
        walkingPoses.emplace_back(modelFolder + "walk_" + std::to_string(i) + ".obj", vec3(0.0f));
}

void Player::respawn(vec3 spawn)
{
    position = spawn;
    yaw = -90.0f;
    pitch = 0.0f;
    forward = vec3(0, 0, -1);
    walkingFrame = -1;
    walkPhase = 0.0f;
}

void Player::turn(float yawChange, float pitchChange)
{
    yaw += yawChange;
    pitch = glm::clamp(pitch + pitchChange, -89.0f, 89.0f);
    const float yawRadians = radians(yaw);
    const float pitchRadians = radians(pitch);
    vec3 direction;
    direction.x = std::cos(yawRadians) * std::cos(pitchRadians);
    direction.y = std::sin(pitchRadians);
    direction.z = std::sin(yawRadians) * std::cos(pitchRadians);
    forward = normalize(direction);
}

void Player::handleInput(GLFWwindow* window, float deltaTime)
{
    const int horizontal = glfwGetKey(window, GLFW_KEY_RIGHT) - glfwGetKey(window, GLFW_KEY_LEFT);
    const int vertical = glfwGetKey(window, GLFW_KEY_UP) - glfwGetKey(window, GLFW_KEY_DOWN);
    turn(horizontal * 90.0f * deltaTime, vertical * 90.0f * deltaTime);

    const vec3 floorForward = normalize(vec3(forward.x, 0, forward.z));
    const vec3 right = cross(floorForward, vec3(0,1,0));
    vec3 movement(0.0f);
    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) movement += floorForward;
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) movement -= floorForward;
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) movement += right;
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) movement -= right;
    if (length(movement) > 0.001f) position += normalize(movement) * 2.5f * deltaTime;
}

bool Player::update(GLFWwindow* window, float deltaTime, const RoomLayout& room)
{
    const vec3 previousPosition = position;
    handleInput(window, deltaTime);

    room.keepInsideWalls(position, 0.25f);
    position.y = room.position.y;

    vec3 step = position - previousPosition;
    step.y = 0.0f;
    const float distance = length(step);
    if (distance > 0.00001f) {
        modelYaw = degrees(std::atan2(step.x, step.z));
        const float strideLength = 1.35f;
        float nextPhase = walkPhase + distance / strideLength;
        bool tookStep = static_cast<int>(nextPhase * 2) > static_cast<int>(walkPhase * 2);
        walkPhase = std::fmod(nextPhase, 1.0f);
        walkingFrame = static_cast<int>(walkPhase * walkingPoses.size());
        return tookStep;
    }
    walkingFrame = -1;
    walkPhase = 0.0f;
    return false;
}

void Player::draw(Shader& shader)
{
    Object& pose = walkingFrame < 0 ? idlePose : walkingPoses[walkingFrame];
    pose.setPosition(position);
    pose.setYaw(modelYaw);
    pose.draw(shader);
}

void Player::beginMouseLook(double x, double y)
{
    lastMouseX = x;
    lastMouseY = y;
    mouseLooking = true;
}

void Player::endMouseLook()
{
    mouseLooking = false;
}

void Player::handleMouseMove(double x, double y)
{
    if (!mouseLooking) return;

    const float sensitivity = 0.1f;
    turn(static_cast<float>(x - lastMouseX) * sensitivity, static_cast<float>(lastMouseY - y) * sensitivity);
    lastMouseX = x;
    lastMouseY = y;
}

vec3 Player::eyePosition() const
{
    return position + vec3(0, 1.5f, 0);
}
