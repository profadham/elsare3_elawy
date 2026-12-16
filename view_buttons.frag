#version 430 core
in vec2 TexCoords;
out vec4 FragColor;
struct Material { sampler2D texture_diffuse1; };
uniform Material material;
uniform int activeButton;
void main()
{
    vec3 color = texture(material.texture_diffuse1, TexCoords).rgb;
    int button = int(TexCoords.x * 4.0);
    bool inStrip = TexCoords.y > 0.86 && TexCoords.y < 0.92;
    if (button == activeButton && inStrip)
        color = vec3(0.99, 0.76, 0.33);
    FragColor = vec4(color, 1.0);
}
