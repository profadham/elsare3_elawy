#pragma once
#include "HallCharacters.h"
#include "HorrorMode.h"
#include "Interaction.h"
using namespace glm;
struct DeskPlace {
    vec3 desk;
    vec3 studentSeat;
};

class ExamScene
{
public:
    HallCharacters& characters;

    DeskPlace grid[9];
    vec3 guardPosition;
    Object hall;
    Object studentDesk;
    Object invigilatorDesk;
    Object chair;
    Object lamp;
    Object clock;
    Object pencilCase;
    Object door;
    Object booklet;

    Object doorFrame, clockCase, middleDesk, middleChair;

    std::vector<InteractionTarget> targets;
    Interaction interaction;

    ExamScene(vec3 position, vec3 size, HallCharacters& people);
    void draw(Shader& shader, bool cutaway, const HorrorMode& horror);

    vec3 lampWorldPosition() const;

    void updateInteraction(bool pressed, vec3 eye, vec3 forward, float deltaTime);
    void resetInteraction();
    float lampEffect() const;
};
