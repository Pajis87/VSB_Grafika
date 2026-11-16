#version 330 core
#define MAX_LIGHTS 4

in vec3 worldPos;
in vec3 worldNorm;
in vec4 vertexColor;
out vec4 FragColor;

struct Light
{
    vec4 position;
    vec4 diffuse;
    vec4 specular;
};

layout (std140) uniform LightBuffer
{
    Light lights[MAX_LIGHTS];
};

uniform int numberOfLights;


uniform vec3 cameraPosition;

void main()
{
    vec4 diffuse = vec4(0.0);
    vec4 specular = vec4(0.0);

    for (int index = 0; index < numberOfLights; index++) {
        vec3 lightPosition = vec3(lights[index].position.xyz);
        vec3 lightDir = normalize(lightPosition - worldPos);
    
        vec3 viewDir = normalize(cameraPosition - worldPos);
        vec3 reflectDir = reflect(-lightDir, normalize(worldNorm));

        float spec = pow(max(dot(viewDir, reflectDir), 0.0), 32);

        float diff = max(dot(lightDir, normalize(worldNorm)), 0.1);
        
        
        diffuse += diff;
        specular += spec;
    }
    vec4 ambient = vec4 (0.1, 0.1, 0.1, 1.0);
    FragColor = (ambient + diffuse * 0.7) * vertexColor + (specular * 0.5 * vec4(1.0, 1.0, 1.0, 1.0));
}