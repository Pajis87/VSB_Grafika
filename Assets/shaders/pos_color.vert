#version 330 core

// Vertex layout: position (0), color (1)
// Per-instance: instanceMatrix (3-6), single identity matrix for non-instanced objects

layout (location = 0) in vec3 position;
layout (location = 1) in vec3 color;
layout (location = 3) in mat4 instanceMatrix; // occupies locations 3-6

out vec3 vertexColor;

uniform mat4 modelMatrix = mat4(1.0); // parent transform of all instances
uniform mat4 viewMatrix = mat4(1.0);
uniform mat4 projectionMatrix = mat4(1.0);


void main()
{
    vertexColor = abs(color);
    gl_Position = projectionMatrix * viewMatrix * modelMatrix * instanceMatrix * vec4(position, 1.0);
}