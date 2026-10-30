#version 330 core

in vec3 worldPos;
in vec3 worldNorm;
in vec4 vertexColor;
out vec4 FragColor;


uniform vec3 cameraPosition;

void main()
{
    vec3 lightPosition = vec3(0.0, 0.0, 0.0);
    vec3 lightDir = normalize(lightPosition - worldPos);

    float diff = max(dot(lightDir, normalize(worldNorm)), 0.0);
    vec4 ambient = vec4 (0.1, 0.1, 0.1, 1.0);
    FragColor = (ambient + diff) * vertexColor;
}