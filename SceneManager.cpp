#include "SceneManager.h"
#include "Player.h"
#include "Views.h"
#include <GLFW/glfw3.h>

using namespace glm;

SceneManager::SceneManager()
    : exam(examRoom.position, examRoom.size, characters),
      evaluation(evaluationRoom.position, evaluationRoom.size, characters)
{
}

const RoomLayout& SceneManager::layout() const
{
    return roomNumber == 1 ? examRoom : evaluationRoom;
}

vec3 SceneManager::spawnPosition() const
{
    if (roomNumber == 1)
        return examRoom.position + vec3(0, 0, examRoom.size.z * 0.38f);
    return evaluationRoom.position + vec3(0, 0, evaluationRoom.size.z / 3.0f);
}

const char* SceneManager::roomName() const
{
    return roomNumber == 1 ? "GUC exam hall" : "GUC evaluation room";
}

bool SceneManager::handleRoomKeys(GLFWwindow* window, Player& player, Views& views)
{
    int requestedRoom = roomNumber;
    if (glfwGetKey(window, GLFW_KEY_1) == GLFW_PRESS) requestedRoom = 1;
    if (glfwGetKey(window, GLFW_KEY_2) == GLFW_PRESS) requestedRoom = 2;
    if (requestedRoom == roomNumber) return false;

    roomNumber = requestedRoom;
    exam.resetInteraction();
    evaluation.resetInteraction();
    player.respawn(spawnPosition());
    views.enterRoom(layout());
    return true;
}

const Interaction& SceneManager::updateInteraction(bool pressed, const Player& player, float deltaTime)
{
    if (roomNumber == 1) {
        exam.updateInteraction(pressed, player.eyePosition(), player.lookDirection(), deltaTime);
        return exam.interaction;
    }
    evaluation.updateInteraction(pressed, player.eyePosition(), player.lookDirection(), deltaTime);
    return evaluation.interaction;
}

vec3 SceneManager::lampWorldPosition() const
{
    return roomNumber == 1 ? exam.lampWorldPosition() : evaluation.lampWorldPosition();
}

float SceneManager::lampEffect() const
{
    return roomNumber == 1 ? exam.lampEffect() : 0.0f;
}

void SceneManager::draw(Shader& shader, bool cutaway, const HorrorMode& horror)
{
    if (roomNumber == 1)
        exam.draw(shader, cutaway, horror);
    else
        evaluation.draw(shader, cutaway, horror);
}
