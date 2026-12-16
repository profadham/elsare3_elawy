#version 430 core
in vec2 TexCoords;
in vec3 worldPosition;
in vec3 worldNormal;
out vec4 FragColor;

struct Material { sampler2D texture_diffuse1; };
uniform Material material;
uniform vec3 viewerPosition;
uniform vec3 moonDirection, moonColor;
uniform vec3 lampPosition, lampColor;
uniform vec3 flashPosition, flashDirection, flashColor;
uniform float innerCone, outerCone;

vec3 illuminate(vec3 albedo, vec3 normal, vec3 toLight, vec3 toViewer, vec3 color)
{
    float diffuse = max(dot(normal, toLight), 0.0);
    if (diffuse == 0.0) return vec3(0.0);
    vec3 reflection = reflect(-toLight, normal);
    float highlight = pow(max(dot(reflection, toViewer), 0.0), 32.0);
    return color * (albedo * diffuse + 0.12 * highlight);
}

void main()
{
    vec4 surface = texture(material.texture_diffuse1, TexCoords);
    vec3 normal = normalize(worldNormal);
    vec3 toViewer = normalize(viewerPosition - worldPosition);
    vec3 lit = 0.15 * surface.rgb;
    lit += illuminate(surface.rgb, normal, normalize(-moonDirection), toViewer, moonColor);

    vec3 toLamp = lampPosition - worldPosition;
    float distToLight = length(toLamp);
    float attenuation = 1.0 / (1.0 + 0.35 * distToLight + 0.44 * distToLight * distToLight);
    lit += attenuation * illuminate(surface.rgb, normal, toLamp / max(distToLight, 0.0001), toViewer, lampColor);

    vec3 toFlash = flashPosition - worldPosition;
    distToLight = length(toFlash);
    toFlash /= max(distToLight, 0.0001);
    float cone = smoothstep(outerCone, innerCone, dot(-toFlash, flashDirection));
    attenuation = 1.0 / (1.0 + 0.09 * distToLight + 0.032 * distToLight * distToLight);
    lit += cone * attenuation * illuminate(surface.rgb, normal, toFlash, toViewer, flashColor);

    FragColor = vec4(lit, surface.a);
}
