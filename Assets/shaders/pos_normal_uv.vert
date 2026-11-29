#version 330 core

// Vertex layout: position (0), normal (1), uv (2)
// Per-instance: instanceMatrix (3-6), single identity matrix for non-instanced objects

layout (location = 0) in vec3 position;
layout (location = 1) in vec3 normal;
layout (location = 2) in vec2 uv;
layout (location = 3) in mat4 instanceMatrix; // occupies locations 3-6

out vec3 worldPos;
out vec3 worldNorm;
out vec2 texCoord;

uniform mat4 modelMatrix = mat4(1.0); // parent transform of all instances
uniform mat4 viewMatrix = mat4(1.0);
uniform mat4 projectionMatrix = mat4(1.0);

uniform float uvScale;


void main() {
    texCoord = uv * uvScale;

    mat4 worldMatrix = modelMatrix * instanceMatrix;
    vec4 wp = worldMatrix * vec4(position, 1.0);
    worldPos = vec3(wp.xyz / wp.w);
    mat3 normalMatrix = mat3(transpose(inverse(worldMatrix)));
    worldNorm = normalize(normalMatrix * normal);

    gl_Position = projectionMatrix * viewMatrix * wp;
}