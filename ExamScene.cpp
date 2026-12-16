#include "ExamScene.h"
#include <glm/gtc/matrix_transform.hpp>
#include <cmath>
#include <string>
using namespace std;
using namespace glm;

namespace {
enum Target { Door, Booklet, Lamp, Desk, Clock, Guard, FirstStudent };
const string campus = "models/campus/";
constexpr float studentDesktopHeight = 0.71f;
constexpr float officeDesktopHeight = 0.79f;
const vec3 clockCenterOffset(0, 0.16f, 0);
const vec3 bookletCameraOffset(0.23f, 0.35f, 0.36f);
constexpr float bookletLift = 0.55f;
constexpr float chairTravel = 0.85f;
}

ExamScene::ExamScene(vec3 position, vec3 size, HallCharacters& people)
    : characters(people),
      hall(campus + "exam_hall/model.obj", position, 0, size / vec3(8, 3.8f, 10)),
      studentDesk("models/school-desk/school-desk.obj", vec3(0), 180),
      invigilatorDesk(campus + "metal_office_desk/model.obj", position + vec3(0, 0, -size.z / 2 + 1.6f)),
      chair(campus + "SchoolChair_01/model.obj", invigilatorDesk.getPosition() + vec3(0, 0, -0.85f)),
      lamp(campus + "desk_lamp_arm_01/model.obj",
           invigilatorDesk.getPosition() + vec3(-0.65f, officeDesktopHeight, 0)),
      clock(campus + "wall_clock/hands.obj", position + vec3(2.25f, 2.0f, -size.z / 2 + 0.04f)),
      pencilCase(campus + "pencil_case/model.obj", position + vec3(-0.15f, studentDesktopHeight, 0.1f)),
      door(campus + "door/leaf.obj", position + vec3(-size.x / 2 + 0.13f, 0, -1), 90),
      booklet(campus + "binder_notebook/model.obj", position + vec3(0.1f, studentDesktopHeight, 0)),
      doorFrame(campus + "door/frame.obj", door.getPosition(), 90),
      clockCase(campus + "wall_clock/case.obj", clock.getPosition()),
      middleDesk("models/school-desk/desk_only.obj", position, 180),
      middleChair("models/school-desk/chair_only.obj", position, 180)
{
    guardPosition = invigilatorDesk.getPosition() + vec3(1.35f, 0, -0.5f);
    const float columnSpacing = size.x * (2.6f / 12.0f);
    const float rowSpacing = size.z * (2.6f / 14.0f);
    int ra2mElKorsi = 0;
    for (int row = -1; row <= 1; ++row) {
        for (int column = -1; column <= 1; ++column) {
            vec3 makanElMaktab = position + vec3(column * columnSpacing, 0, row * rowSpacing);
            grid[ra2mElKorsi++] = {makanElMaktab, makanElMaktab + vec3(0,0.5f,0.5f)};
        }
    }

    targets = {{Door, "Door", door.getPosition() + vec3(0, 1.0f, 0), vec3(2.7f, 0.12f, 0.8f), 2.8f, 42},
               {Booklet, "Exam booklet", booklet.getPosition(), bookletCameraOffset, 2.0f, 30},
               {Lamp, "Desk lamp", lamp.getPosition() + vec3(0, 0.3f, 0), vec3(0.6f, 0.34f, 1.1f), 2.0f, 38},
               {Desk, "Empty middle chair", middleChair.getPosition() + vec3(0, 0.42f, 0.60f), vec3(1.8f, 0.85f, 1.1f),
                1.85f, 35},
               {Clock, "Wall clock", clock.getPosition() + clockCenterOffset, vec3(0, 0.02f, 0.60f), 2.5f, 30},
               {Guard, "Front invigilator", guardPosition + vec3(0, 1.35f, 0), vec3(0.8f, 0.18f, 2.5f), 2.6f, 38}};
    for (int i = 0; i < 9; ++i) {
        if (i == 4) continue;
        targets.push_back({FirstStudent + i, "Seated student", grid[i].studentSeat + vec3(0, 0.67f, 0),
                           vec3(0.7f, 0.2f, -1.1f), 1.9f, 32});
    }
}

vec3 ExamScene::lampWorldPosition() const
{
    return booklet.getPosition() + vec3(0, 0.5f, 0);
}

void ExamScene::draw(Shader& shader, bool cutaway, const HorrorMode& horror)
{
    float amount = interaction.amount(Desk);
    float rattle = 0.06f * amount * std::sin(35.0f * interaction.elapsed);
    float slide = chairTravel * amount;
    if (horror.active && interaction.active != Desk) slide += 0.28f * (1.0f - std::cos(2.0f * horror.time));
    float guardYaw = 120.0f + interaction.amount(Guard) * std::remainder(interaction.facing - 120.0f, 360.0f);
    float shake = interaction.amount(Clock) * 0.025f * std::sin(36 * interaction.elapsed);
    mat4 clockFrame = translate(mat4(1), vec3(shake, 0, 0));
    float spins = 0;
    if (interaction.active == Clock)
        spins = 1080.0f * smoothstep(0.0f, 3.0f, interaction.elapsed);

    float opening = 0;
    if (interaction.active == Door) {
        float time = interaction.elapsed;
        if (time < 1.35f) opening = smoothstep(0.0f, 1.35f, time);
        else if (time <= 2.1f) opening = 1;
        else opening = 1.0f - smoothstep(2.1f, 2.32f, time);
    }
    float lift = interaction.amount(Booklet);
    mat4 floating = translate(mat4(1), vec3(0, bookletLift * lift, 0));

    if (cutaway) glEnable(GL_CULL_FACE);
    hall.draw(shader);
    if (cutaway) glDisable(GL_CULL_FACE);
    invigilatorDesk.draw(shader);
    middleDesk.draw(shader, translate(mat4(1), vec3(rattle, 0, 0)));
    middleChair.draw(shader, translate(mat4(1), vec3(0, 0, slide)));
    chair.draw(shader);
    mat4 guardPose = translate(mat4(1), guardPosition);
    guardPose = rotate(guardPose, radians(guardYaw), vec3(0,1,0));
    characters.drawInvigilator(shader, guardPose);
    lamp.draw(shader);
    clockCase.draw(shader, clockFrame);
    clock.draw(shader, pivotTurn(translate(clockFrame, vec3(0, 0, 0.023f)), clock.getPosition() + clockCenterOffset,
                                 spins, vec3(0,0,1)));
    pencilCase.draw(shader);
    doorFrame.draw(shader);
    door.draw(shader, pivotTurn(mat4(1), door.getPosition() + vec3(0.02f, 0, -0.40f), 85.0f * opening, vec3(0,1,0)));
    booklet.draw(shader, pivotTurn(floating, booklet.getPosition(), 200.0f * lift, vec3(0,1,0)));
    for (int i = 0; i < 9; ++i) {
        if (i == 4) continue;
        studentDesk.draw(shader, translate(mat4(1), grid[i].desk));
    }
    for (int i = 0; i < 9; ++i) {
        if (i == 4) continue;
        float fear = interaction.amount(FirstStudent + i);
        float headTurn = glm::clamp(std::remainder(interaction.facing - 180.0f, 360.0f), -80.0f, 80.0f);
        shader.setFloat("headTurn", radians(headTurn * fear));
        vec3 tremble(0.045f * fear * std::sin(40.0f * interaction.elapsed), 0, 0);
        characters.drawStudent(shader, translate(mat4(1), grid[i].studentSeat + tremble), horror.studentStrike(i));
        shader.setFloat("headTurn", 0);
    }
}

void ExamScene::updateInteraction(bool pressed, vec3 eye, vec3 forward, float deltaTime)
{
    interaction.update(targets, pressed, eye, forward, deltaTime);
    if (interaction.active == Desk) {
        const float slide = chairTravel * interaction.amount(Desk);
        const vec3 point = middleDesk.getPosition() + vec3(0, 0.40f, 0.2f + slide * 0.5f);
        const vec3 offset(1.10f + slide * 0.55f, 0.5f, 0.3f);
        interaction.focus = point;
        interaction.cameraEye = point + offset;
    } else if (interaction.active == Booklet) {
        vec3 point = booklet.getPosition() + vec3(0, bookletLift * interaction.amount(Booklet), 0);
        interaction.focus = point;
        interaction.cameraEye = point + bookletCameraOffset;
    }
}

void ExamScene::resetInteraction()
{
    interaction = {};
}

float ExamScene::lampEffect() const
{
    return interaction.amount(Lamp);
}
