#version 330 core

layout (location = 0) in vec3 position;
layout (location = 1) in vec3 normal;
layout (location = 2) in vec2 uv;

out vec3 worldPos;
out vec3 worldNorm;

uniform mat4 modelMatrix = mat4(1.0);
uniform mat4 viewMatrix = mat4(1.0);
uniform mat4 projectionMatrix = mat4(1.0);

uniform float uvScale;
out vec2 texCoord;


void main() {
    texCoord = uv * uvScale;

    vec4 wp = modelMatrix * vec4(position, 1.0);
    worldPos = vec3(wp.xyz / wp.w);
    mat3 normalMatrix = mat3(transpose(inverse(modelMatrix)));
    worldNorm = normalize(normalMatrix * normal);

    gl_Position = projectionMatrix * viewMatrix * modelMatrix * vec4(position, 1.0);
}