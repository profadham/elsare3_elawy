#include "EvalScene.h"
#include <glm/gtc/matrix_transform.hpp>
#include <cmath>
#include <algorithm>
#include <random>

using namespace glm;

namespace {
    const std::string campus = "models/campus/";
    constexpr float tabletopHeight = 0.79f;
    constexpr float seatHeight = 0.51f;
    constexpr float laptopScale = 0.8f;
    const vec3 laptopHinge(0, 0.068f, -0.165f);
    const vec3 boardMessageOffset(0, 1.24f, 0.4f);
    const vec3 screenImageOffset(0, 1.78f, 0.36f);
    const vec3 remoteCameraOffset(0.14f, 0.24f, 0.25f);
    constexpr float remoteLift = 0.5f;
    const vec3 micPivot(0, 1.4f, 0.38f);
    constexpr float micLift = 0.4f;
    enum Target {
        Remote,
        Mic,
        Screen,
        Board,
        FirstChair,
        FirstLaptop = FirstChair + 6,
        FirstGuard = FirstLaptop + 10
    };

    mat4 pose(mat4 parent, vec3 position, float yaw = 0)
    {
        return rotate(translate(parent, position), radians(yaw), vec3(0,1,0));
    }
}

EvalScene::EvalScene(vec3 center, vec3 size, HallCharacters& people)
    : characters(people),
      hall(campus + "evaluation_room/model.obj", center, 0, size / vec3(9.6f, 4.5f, 12)),
      labDesk(campus + "evaluation_furniture/lab_workbench.obj", vec3(0)),
      laptop(campus + "classic_laptop/lid.obj", vec3(0), 0, vec3(laptopScale)),
      chair(campus + "evaluation_furniture/sled_chair.obj", vec3(0)),
      meetingTable(campus + "evaluation_furniture/conference_table.obj", center),
      remote(campus + "tv-remote-control/tv-remote-control.obj", center + vec3(1.2f, tabletopHeight, 0.35f)),
      microphone(campus + "microphone-with-foot/mic.obj", center + vec3(2.15f, 0, 0.6f)),
      screen(campus + "projector_screen/model.obj", center + vec3(1.6f, 0, -size.z / 2 + 1.2f), 0, vec3(1.45f)),
      board(campus + "standing_chalkboard_01/model.obj", center + vec3(-2.3f, 0, -size.z / 2 + 1.2f), 0,
            vec3(1.25f)),
      projector(campus + "video-projector/video-projector.obj", center + vec3(0, size.y - 0.2f, -1), 180),
      laptopBase(campus + "classic_laptop/base.obj", vec3(0), 0, vec3(laptopScale)),
      micStand(campus + "microphone-with-foot/stand.obj", microphone.getPosition()),
      warning(campus + "interaction_signs/warning.obj", vec3(0), 0, vec3(0.35f, 0.28f, 1)),
      message(campus + "interaction_signs/board.obj", board.getPosition() + boardMessageOffset, 0,
              vec3(0.94f, 0.60f, 1)),
      apparition(campus + "interaction_signs/screen.obj", screen.getPosition() + screenImageOffset, 0,
                 vec3(1.45f, 1.42f, 1))
{
    const float wallDeskX = size.x / 2 - 0.65f;
    const float rowSpacing = size.z * (2.45f / 14.0f);
    int ra2mElKorsi = 0;
    for (int side : {-1, 1}) {
        const float deskYaw = -side * 90.0f;
        for (int row = -2; row <= 2; ++row) {
            vec3 makanElMaktab = center + vec3(side * wallDeskX, 0, row * rowSpacing);
            Station station;
            station.desk = pose(mat4(1), makanElMaktab, deskYaw);
            station.laptop = pose(station.desk, vec3(0, tabletopHeight, 0));
            station.chair = pose(station.desk, vec3(0,0,1), 180);
            station.student = pose(station.desk, vec3(0, seatHeight, 1));
            station.guard = pose(station.desk, vec3(0, 0, 1.85f), 180);
            station.guardYaw = deskYaw + 180.0f;
            stations.push_back(station);
        }
        for (int seat = -1; seat <= 1; ++seat) {
            vec3 position = center + vec3(seat * 1.1f, 0, side * 1.15f);
            meetingSeats[ra2mElKorsi++] = {position, side, side > 0 ? 180.0f : 0.0f};
        }
    }
    occupied.assign(stations.size(), false);
    std::fill_n(occupied.begin(), stations.size() / 2, true);
    std::mt19937 random(std::random_device{}());
    std::shuffle(occupied.begin(), occupied.end(), random);

    targets = {
        {Remote, "Remote control", remote.getPosition(), remoteCameraOffset, 1.8f, 32},
        {Mic, "Microphone", microphone.getPosition() + vec3(0, 1.47f, 0.38f), vec3(0.55f, 0.38f, 0.70f), 2.0f, 38},
        {Screen, "Projector screen", screen.getPosition() + screenImageOffset, vec3(0, 0, 2.28f), 3.0f, 40},
        {Board, "Chalkboard", board.getPosition() + boardMessageOffset, vec3(0, 0.04f, 1.85f), 2.6f, 36}};
    for (int i = 0; i < 6; ++i) {
        const MeetingSeat& seat = meetingSeats[i];
        targets.push_back({FirstChair + i, "Meeting chair", seat.position + vec3(0, 0.48f, 0),
                           vec3(0.84f, 0.7f, seat.side * 2.0f), 1.9f, 38});
    }
    for (int i = 0; i < static_cast<int>(stations.size()); ++i) {
        const Station& station = stations[i];
        mat3 orientation(station.desk);
        vec3 laptopFocus = vec3(station.laptop[3]) + vec3(0, 0.22f, 0);
        targets.push_back(
            {FirstLaptop + i, "Laptop", laptopFocus, orientation * vec3(0.26f, 0.28f, 0.85f), 1.85f, 35});
        if (occupied[i]) {
            vec3 guardFocus = vec3(station.guard[3]) + vec3(0, 1.45f, 0);
            targets.push_back(
                {FirstGuard + i, "Invigilator", guardFocus, orientation * vec3(0.65f, 0.14f, 1.75f), 2.4f, 33});
        }
    }
}

vec3 EvalScene::lampWorldPosition() const
{
    return meetingTable.getPosition() + vec3(0, 2.5f, 0);
}

void EvalScene::draw(Shader& shader, bool cutaway, const HorrorMode& horror)
{
    if (cutaway) glEnable(GL_CULL_FACE);
    hall.draw(shader);
    if (cutaway) glDisable(GL_CULL_FACE);

    for (int i = 0; i < static_cast<int>(stations.size()); ++i) {
        const auto& station = stations[i];
        labDesk.draw(shader, station.desk);
        const float open = interaction.amount(FirstLaptop + i);
        laptopBase.draw(shader, station.laptop);
        float lidAngle = -25.0f * open;
        if (horror.active && interaction.active != FirstLaptop + i)
            lidAngle += 34.0f * (1.0f - std::cos(1.6f * horror.time + i));
        const mat4 lid = pivotTurn(station.laptop, laptopHinge, lidAngle, vec3(1,0,0));
        laptop.draw(shader, lid);
        if (open > 0.01f) warning.draw(shader, pose(lid, vec3(0, 0.265f, -0.16f)));
        chair.draw(shader, station.chair);
        if (occupied[i]) {
            characters.drawStudent(shader, station.student, horror.studentStrike(i));
            const float advance = interaction.amount(FirstGuard + i);
            const float homeYaw = station.guardYaw;
            const float turn = std::remainder(interaction.facing - homeYaw, 360.0f);
            mat4 guard = rotate(station.guard, radians(turn * advance), vec3(0,1,0));
            characters.drawInvigilator(shader, translate(guard, vec3(0, 0, 0.55f * advance)));
        }
    }
    meetingTable.draw(shader);
    for (int i = 0; i < 6; ++i) {
        const MeetingSeat& seat = meetingSeats[i];
        float pull = interaction.amount(FirstChair + i);
        vec3 position = seat.position + vec3(0, 0, seat.side * 0.8f * pull);
        float yaw = seat.yaw + std::remainder(interaction.facing - seat.yaw, 360.0f) * pull;
        chair.draw(shader, pose(mat4(1), position, yaw));
    }
    float levitate = interaction.amount(Remote);
    mat4 lift = translate(mat4(1), vec3(0, remoteLift * levitate, 0));
    remote.draw(shader, pivotTurn(lift, remote.getPosition(), 300.0f * levitate, vec3(0,1,0)));
    micStand.draw(shader);
    float rise = interaction.amount(Mic);
    lift = translate(mat4(1), vec3(0, micLift * rise, 0));
    microphone.draw(shader, pivotTurn(lift, microphone.getPosition() + micPivot, 270.0f * rise, vec3(0,1,0)));
    screen.draw(shader);
    if (interaction.active == Screen && (interaction.elapsed > 0.55f || std::sin(32.0f * interaction.elapsed) > 0))
        apparition.draw(shader);
    float shake = 0.045f * interaction.amount(Board) * std::sin(30.0f * interaction.elapsed);
    mat4 boardFrame = translate(mat4(1), vec3(shake, 0, 0));
    board.draw(shader, boardFrame);
    if (interaction.active == Board) message.draw(shader, boardFrame);
    projector.draw(shader);
}

void EvalScene::updateInteraction(bool pressed, vec3 eye, vec3 forward, float deltaTime)
{
    interaction.update(targets, pressed, eye, forward, deltaTime);
    if (interaction.active == Mic) {
        const vec3 point = microphone.getPosition() + micPivot + vec3(0, micLift * interaction.amount(Mic), 0);
        const vec3 offset(0.13f, 0.21f, 0.05f);
        interaction.focus = point;
        interaction.cameraEye = point + offset;
    } else if (interaction.active == Remote) {
        vec3 point = remote.getPosition() + vec3(0, remoteLift * interaction.amount(Remote), 0);
        interaction.focus = point;
        interaction.cameraEye = point + remoteCameraOffset;
    }
}
