#pragma once

#include "EvalScene.h"
#include "ExamScene.h"
#include "RoomLayout.h"

using namespace glm;

class Player;
class Views;
struct GLFWwindow;
class SceneManager
{
public:
    int roomNumber = 1;

    RoomLayout examRoom{{0, 0, 0}, {12.0f, 3.8f, 14.0f}};
    RoomLayout evaluationRoom{{0, 0, 0}, {12.0f, 4.5f, 14.0f}};
    HallCharacters characters;
    ExamScene exam;
    EvalScene evaluation;
    SceneManager();

    const RoomLayout& layout() const;
    vec3 spawnPosition() const;
    const char* roomName() const;
    bool handleRoomKeys(GLFWwindow* window, Player& player, Views& views);

    const Interaction& updateInteraction(bool pressed, const Player& player, float deltaTime);
    vec3 lampWorldPosition() const;
    float lampEffect() const;
    void draw(Shader& shader, bool cutaway, const HorrorMode& horror);
};
