#include "Views.h"
#include "Player.h"

#include <GLFW/glfw3.h>

using namespace glm;

Views::Views(const RoomLayout& room)
    : buttons("models/view_buttons/buttons.obj"), buttonShader("model.vert", "view_buttons.frag")
{
    enterRoom(room);
}

void Views::enterRoom(const RoomLayout& room)
{
    const vec3 size = room.size;
    const vec3 center = room.position + vec3(0, size.y / 2, 0);
    topCamera.FrameRoom(center, size, vec3(0, 1, 0), vec3(0, 0, -1));
    frontCamera.FrameRoom(center, size, vec3(0, 0.22f, 1), vec3(0, 1, 0));
    sideCamera.FrameRoom(center, size, vec3(1, 0.22f, 0), vec3(0, 1, 0));
    firstPersonCamera.Zoom = ZOOM;
}

bool Views::setFramebufferSize(int width, int height)
{
    framebufferWidth = width;
    framebufferHeight = height;
    if (width < 1 || height < 2) {
        barWidth = barHeight = 0;
        return false;
    }

    barWidth = glm::min(width, 620);
    barHeight = glm::clamp(barWidth * 88 / 1024, 1, height - 1);
    barLeft = (width - barWidth) / 2;
    return true;
}

void Views::select(int index)
{
    if (index == perspectiveButton && viewButton == perspectiveButton)
        thirdPerson = !thirdPerson;
    viewButton = index;
}

void Views::handleInput(GLFWwindow* window)
{
    for (int i = 0; i < 4; ++i) {
        bool down = glfwGetKey(window, GLFW_KEY_F1 + i) == GLFW_PRESS;
        if (i == perspectiveButton) down = down || glfwGetKey(window, GLFW_KEY_V) == GLFW_PRESS;
        if (down && !keyHeld[i]) select(i);
        keyHeld[i] = down;
    }
}

bool Views::handleClick(GLFWwindow* window, double x, double y)
{
    int width, height;
    glfwGetWindowSize(window, &width, &height);
    if (width < 1 || height < 1 || barWidth == 0) return false;

    const double barX = x * framebufferWidth / width - barLeft;
    const double barY = (height - y) * framebufferHeight / height;
    if (barX < 0 || barX >= barWidth || barY < 0 || barY >= barHeight) return false;

    select(static_cast<int>(4 * barX / barWidth));
    return true;
}

void Views::handleScroll(float offset)
{
    firstPersonCamera.ProcessMouseScroll(offset);
}

void Views::update(const Player& player, const RoomLayout& room)
{
    if (isOverview()) return;

    const vec3 eyePosition = player.eyePosition();
    const vec3 forward = player.lookDirection();
    const vec3 up(0, 1, 0);
    if (!thirdPerson) {
        firstPersonCamera.SetLookAt(eyePosition, eyePosition + forward, up);
        return;
    }

    const vec3 target = eyePosition - vec3(0, 0.35f, 0);
    vec3 eye = target - forward * 2.4f + vec3(0, 0.72f, 0);
    room.keepInsideWalls(eye, 0.12f);
    eye.y = glm::clamp(eye.y, room.position.y + 0.15f, room.position.y + room.size.y - 0.15f);
    thirdPersonCamera.SetLookAt(eye, target + forward * 0.35f, up);
    thirdPersonCamera.Zoom = firstPersonCamera.Zoom;
}

const Camera& Views::activeCamera() const
{
    if (viewButton == 0) return topCamera;
    if (viewButton == 1) return frontCamera;
    if (viewButton == 2) return sideCamera;
    return thirdPerson ? thirdPersonCamera : firstPersonCamera;
}

static mat4 shakeView(const mat4& view, const HorrorMode& horror)
{
    if (!horror.active) return view;
    float roll = 0.008f * std::sin(13.0f * horror.time) + 0.004f * std::sin(21.0f * horror.time);
    return rotate(mat4(1.0f), roll, vec3(0, 0, 1)) * view;
}

void Views::applyCamera(Shader& shader, const HorrorMode& horror) const
{
    const int sceneHeight = framebufferHeight - barHeight;
    glViewport(0, barHeight, framebufferWidth, sceneHeight);
    const float aspect = static_cast<float>(framebufferWidth) / sceneHeight;
    const Camera& camera = activeCamera();
    shader.use();
    shader.setMat4("projection", camera.GetProjectionMatrix(aspect));
    shader.setMat4("view", shakeView(camera.GetViewMatrix(), horror));
}

void Views::applyCloseUp(Shader& shader, vec3 eye, vec3 focus, const HorrorMode& horror) const
{
    const float aspect = static_cast<float>(framebufferWidth) / (framebufferHeight - barHeight);
    shader.setMat4("view", shakeView(lookAt(eye, focus, vec3(0, 1, 0)), horror));
    shader.setMat4("projection", perspective(radians(52.0f), aspect, 0.035f, 100.0f));
}

void Views::drawButtons()
{
    glViewport(barLeft, 0, barWidth, barHeight);
    glDisable(GL_DEPTH_TEST);
    buttonShader.use();
    buttonShader.setMat4("projection", ortho(0.0f, 1.0f, 0.0f, 1.0f));
    buttonShader.setMat4("view", mat4(1.0f));
    buttonShader.setMat4("model", mat4(1.0f));
    buttonShader.setInt("activeButton", viewButton);
    buttons.Draw(buttonShader);
    glEnable(GL_DEPTH_TEST);
}
