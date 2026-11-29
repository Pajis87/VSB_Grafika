#version 330 core

layout (location = 0) in vec3 position;
layout (location = 1) in vec3 normal;
layout (location = 2) in vec3 color;
layout (location = 3) in mat4 instanceMatrix;

out vec3 vertexColor;
vec3 vert_color = vec3(0.0, 0.6, 0.0);

uniform mat4 modelMatrix = mat4(1.0);
uniform mat4 viewMatrix = mat4(1.0);
uniform mat4 projectionMatrix = mat4(1.0);


void main()
{
    float shade = 0.1 + 0.4 * abs(normal.y) + position.y * 0.02;
    if (gl_VertexID>36443) {
        vert_color = vec3(0.0f, shade, 0.0f);
    }
    else {
        vert_color = vec3(0.3, 0.25, 0.0);
    }

    vertexColor = abs(vert_color);
    gl_Position = projectionMatrix * viewMatrix * modelMatrix * instanceMatrix * vec4(position, 1.0);
}