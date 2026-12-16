#pragma once
#include "model.h"
#include <string>
using namespace std;
using namespace glm;

class Object
{
    Model asset;
    vec3 position;
    vec3 scale;
    float yaw;

public:
    Object(const string& path, vec3 position, float yaw = 0.0f, vec3 scale = vec3(1.0f));
    vec3 getPosition() const { return position; }
    vec3 getScale() const { return scale; }
    float getYaw() const { return yaw; }

    void setPosition(vec3 newPosition) { position = newPosition; }
    void setScale(vec3 newScale) { scale = newScale; }
    void setYaw(float degrees) { yaw = degrees; }

    void draw(Shader& shader, const mat4& parent = mat4(1.0f));
};
