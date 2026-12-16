#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>

#define STB_IMAGE_IMPLEMENTATION
#include "model.h"
#undef STB_IMAGE_IMPLEMENTATION

#include "SceneManager.h"
#include "Player.h"
#include "Views.h"
#include "Lighting.h"
#include "AudioManager.h"

struct WindowControls {
    Player& player;
    Views& views;
};

void mouseButtonCallback(GLFWwindow* window, int button, int action, int)
{
    if (button != GLFW_MOUSE_BUTTON_LEFT) return;

    auto& controls = *static_cast<WindowControls*>(glfwGetWindowUserPointer(window));
    if (action == GLFW_PRESS) {
        double x, y;
        glfwGetCursorPos(window, &x, &y);
        if (!controls.views.handleClick(window, x, y)) controls.player.beginMouseLook(x, y);
    } else if (action == GLFW_RELEASE) {
        controls.player.endMouseLook();
    }
}

void cursorPosCallback(GLFWwindow* window, double x, double y)
{
    auto& controls = *static_cast<WindowControls*>(glfwGetWindowUserPointer(window));
    controls.player.handleMouseMove(x, y);
}

void scrollCallback(GLFWwindow* window, double, double offset)
{
    auto& controls = *static_cast<WindowControls*>(glfwGetWindowUserPointer(window));
    controls.views.handleScroll(static_cast<float>(offset));
}

static void updateWindowTitle(GLFWwindow* window, const char* roomName, const Interaction& interaction,
                              bool horrorOn, std::string& previousTitle)
{
    std::string title = roomName;
    if (interaction.active >= 0)
        title += " | Interacting";
    else if (interaction.prompt)
        title += std::string(" | Press E: ") + interaction.prompt;
    else
        title += " | Approach an object and look at it | E: interact | 1/2: room";
    title += horrorOn ? " | H: Horror ON" : " | H: Horror OFF";
    if (title != previousTitle) {
        glfwSetWindowTitle(window, title.c_str());
        previousTitle = title;
    }
}

int main()
{
    if (!glfwInit()) return -1;

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWmonitor* monitor = glfwGetPrimaryMonitor();
    const GLFWvidmode* mode = monitor ? glfwGetVideoMode(monitor) : nullptr;
    GLFWwindow* window = mode
        ? glfwCreateWindow(mode->width, mode->height, "GUC campus", monitor, nullptr)
        : glfwCreateWindow(800, 600, "GUC campus", nullptr, nullptr);
    if (!window) {
        std::cerr << "Failed to create window\n";
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cerr << "Failed to init GLAD\n";
        glfwTerminate();
        return -1;
    }

    glEnable(GL_DEPTH_TEST);
    glClearColor(0.24f, 0.12f, 0.20f, 1.0f);
    glfwSwapInterval(1);

    Shader sceneShader("model.vert", "model.frag");
    SceneManager scenes;
    Player player("models/campus/uniformed_student/", scenes.spawnPosition());
    Views views(scenes.layout());
    Lighting lighting;
    HorrorMode horror;
    AudioManager audio;

    WindowControls controls{player, views};
    glfwSetWindowUserPointer(window, &controls);
    glfwSetMouseButtonCallback(window, mouseButtonCallback);
    glfwSetCursorPosCallback(window, cursorPosCallback);
    glfwSetScrollCallback(window, scrollCallback);

    std::string previousTitle;
    bool eWasDown = false;
    double lastFrame = glfwGetTime();
    while (!glfwWindowShouldClose(window)) {
        const double currentFrame = glfwGetTime();
        const float deltaTime = static_cast<float>(currentFrame - lastFrame);
        lastFrame = currentFrame;

        if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) break;

        if (horror.update(glfwGetKey(window, GLFW_KEY_H) == GLFW_PRESS, deltaTime))
            audio.play(Sound::Horror);
        if (scenes.handleRoomKeys(window, player, views))
            audio.play(Sound::Room);
        const RoomLayout& room = scenes.layout();

        int framebufferWidth, framebufferHeight;
        glfwGetFramebufferSize(window, &framebufferWidth, &framebufferHeight);
        if (!views.setFramebufferSize(framebufferWidth, framebufferHeight)) {
            glfwPollEvents();
            continue;
        }

        if (player.update(window, deltaTime, room)) audio.play(Sound::Footstep);
        views.handleInput(window);
        if (lighting.handleInput(window)) audio.play(Sound::Light);
        views.update(player, room);

        const bool eDown = glfwGetKey(window, GLFW_KEY_E) == GLFW_PRESS;
        const bool interact = eDown && !eWasDown;
        const Interaction& interaction = scenes.updateInteraction(interact, player, deltaTime);
        if (interaction.started) audio.play(Sound::Interaction);
        eWasDown = eDown;
        const bool closeUp = interaction.active >= 0;
        updateWindowTitle(window, scenes.roomName(), interaction, horror.active, previousTitle);

        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        views.applyCamera(sceneShader, horror);
        if (closeUp) views.applyCloseUp(sceneShader, interaction.cameraEye, interaction.focus, horror);
        lighting.update(player, scenes.lampWorldPosition(), scenes.lampEffect(), interaction.elapsed, horror);
        lighting.apply(sceneShader, closeUp ? interaction.cameraEye : views.eyePosition());
        bool cutaway = views.isOverview() && !closeUp;
        scenes.draw(sceneShader, cutaway, horror);
        if (!closeUp && views.showsPlayer()) player.draw(sceneShader);
        views.drawButtons();
        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwTerminate();
    return 0;
}
