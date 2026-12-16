#include "Object.h"
#include <glm/gtc/matrix_transform.hpp>

using namespace glm;

Object::Object(const string& path, vec3 position, float yaw, vec3 scale)
    : asset(path), position(position), scale(scale), yaw(yaw)
{
}

void Object::draw(Shader& shader, const mat4& parent)
{
    mat4 modelMatrix = translate(parent, position);
    modelMatrix = rotate(modelMatrix, radians(yaw), vec3(0, 1, 0));
    modelMatrix = glm::scale(modelMatrix, scale);
    shader.setMat4("model", modelMatrix);
    asset.Draw(shader);
}
