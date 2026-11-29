#version 330 core
#define MAX_LIGHTS 30

in vec3 worldPos;
in vec3 worldNorm;
out vec4 FragColor;
in vec2 texCoord;

uniform sampler2D textureUnitID;

struct Light {
    vec4 position_type;
    vec4 direction_intensity;
    vec4 color_enabled;
    vec4 attenuation;
    vec4 spotySize;
};

layout (std140) uniform LightBuffer {
    Light lights[MAX_LIGHTS];
};

uniform int numberOfLights;
uniform vec3 cameraPosition;
uniform float shininess;
uniform float ambient;
uniform vec3 diffuseColor = vec3(1.0); // material tint, multiplies the texture color

void main() {
    vec4 texColor = texture(textureUnitID, texCoord);
    if (texColor.a < 0.1) {
        discard;
    }
    vec3 baseColor = texColor.rgb * diffuseColor;

    vec3 norm = normalize(worldNorm);
    vec3 viewDir = normalize(cameraPosition - worldPos);

    vec3 totalDiffuse = vec3(0.0);
    vec3 totalSpecular = vec3(0.0);

    for (int i = 0; i < numberOfLights; i++) {
        if (lights[i].color_enabled.w < 0.5) {
            continue;
        }
        int type = int(lights[i].position_type.w + 0.5);
        vec3 lightColor = lights[i].color_enabled.rgb * lights[i].direction_intensity.w;

        vec3 lightDir;
        float attenuation = 1.0;

        if (type == 0) {
            lightDir = normalize(-lights[i].direction_intensity.xyz);
        } else {
            vec3 toLight = lights[i].position_type.xyz - worldPos;
            float dist = length(toLight);
            lightDir = toLight / dist;

            attenuation = 1.0 / (
                lights[i].attenuation.x +
                lights[i].attenuation.y * dist +
                lights[i].attenuation.z * (dist * dist)
            );

            if (type == 2) {
                float theta = dot(lightDir, normalize(-lights[i].direction_intensity.xyz));
                float innerCutOff = lights[i].spotySize.x;
                float outerCutOff = lights[i].spotySize.y;
                float epsilon = max(innerCutOff - outerCutOff, 0.0001);
                float spotIntensity = clamp((theta - outerCutOff) / epsilon, 0.0, 1.0);
                attenuation *= spotIntensity;
            }
        }

        float diff = max(dot(norm, lightDir), 0.0);

        vec3 halfwayDir = normalize(lightDir + viewDir);
        float spec = pow(max(dot(norm, halfwayDir), 0.0), shininess);

        totalDiffuse += diff * lightColor * attenuation;
        totalSpecular += spec * lightColor * attenuation;
    }

    vec3 result = (vec3(ambient) + totalDiffuse * 0.7) * baseColor + (totalSpecular * 0.5);
    FragColor = vec4(result, 1.0);
}