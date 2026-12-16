#pragma once
#include "HallCharacters.h"
#include "HorrorMode.h"
#include "Interaction.h"
#include <vector>

using namespace glm;

class EvalScene
{
public:
    std::vector<InteractionTarget> targets;
    Interaction interaction;

    EvalScene(vec3 center, vec3 size, HallCharacters& people);
    void draw(Shader& shader, bool cutaway, const HorrorMode& horror);
    void updateInteraction(bool pressed, vec3 eye, vec3 forward, float deltaTime);
    vec3 lampWorldPosition() const;
    void resetInteraction() { interaction = {}; }

private:
    HallCharacters& characters;
    struct Station {
        mat4 desk, laptop, chair, student, guard;
        float guardYaw;
    };
    struct MeetingSeat {
        vec3 position;
        int side;
        float yaw;
    };
    MeetingSeat meetingSeats[6];
    Object hall, labDesk, laptop, chair, meetingTable, remote, microphone, screen, board, projector;
    std::vector<Station> stations;
    std::vector<bool> occupied;
    Object laptopBase, micStand, warning, message, apparition;
};
