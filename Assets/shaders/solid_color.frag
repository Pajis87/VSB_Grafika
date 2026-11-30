#version 330 core

out vec4 FragColor;

uniform vec3 diffuseColor = vec3(1.0);

void main()
{
    FragColor = vec4(diffuseColor, 1.0);
}