#version 330 core

in vec3 vertexColor;
out vec4 FragColor;

uniform vec3 diffuseColor = vec3(1.0);

void main()
{
    FragColor = vec4(vertexColor * diffuseColor, 1.0);
}