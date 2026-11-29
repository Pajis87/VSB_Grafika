#version 330 core

// Unlit, single color - ignores vertex colors, textures and lights
out vec4 FragColor;

uniform vec3 diffuseColor = vec3(1.0);

void main()
{
    FragColor = vec4(diffuseColor, 1.0);
}