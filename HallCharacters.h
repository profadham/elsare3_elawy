#pragma once
#include "Object.h"

using namespace glm;

class HallCharacters
{
    Object student;
    Object invigilator;

public:
    HallCharacters()
        : student("models/campus/scared_student/model.obj", vec3(0), 180.0f),
          invigilator("models/campus/invigilator/model.obj", vec3(0))
    {
    }

    void drawStudent(Shader& shader, const mat4& seat, float strike)
    {
        shader.setFloat("studentStrike", strike);
        student.draw(shader, seat);
        shader.setFloat("studentStrike", 0.0f);
    }

    void drawInvigilator(Shader& shader, const mat4& feet)
    {
        invigilator.draw(shader, feet);
    }
};
