#version 430 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aNormal;
layout (location = 2) in vec2 aTexCoords;

out vec2 TexCoords;
out vec3 worldPosition;
out vec3 worldNormal;
uniform float headTurn;
uniform float studentStrike;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

void main()
{
    TexCoords = aTexCoords;
    vec3 localPosition = aPos;
    vec3 localNormal = aNormal;
    if (studentStrike != 0.0) {
        float inFront = smoothstep(0.18, 0.36, localPosition.z);
        float aboveLap = smoothstep(0.20, 0.40, localPosition.y);
        float belowFace = 1.0 - smoothstep(0.56, 0.64, localPosition.y);
        float arm = inFront * aboveLap * belowFace;
        localPosition.yz += vec2(-0.179, 0.035) * studentStrike * arm;
    }
    if (headTurn != 0.0 && localPosition.y > 0.61) {
        float angle = headTurn * smoothstep(0.61, 0.74, localPosition.y);
        mat2 turn = mat2(cos(angle), -sin(angle), sin(angle), cos(angle));
        localPosition.xz = turn * localPosition.xz;
        localNormal.xz = turn * localNormal.xz;
    }
    worldNormal = mat3(transpose(inverse(model))) * localNormal;
    worldPosition = vec3(model * vec4(localPosition, 1.0));
    gl_Position = projection * view * vec4(worldPosition, 1.0);
}
