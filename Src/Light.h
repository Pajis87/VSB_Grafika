// This file was created by Pavel Brazda - BRA0241

#ifndef LIGHT_H
#define LIGHT_H

#include "SceneObject.h"
#include "includer.h"


struct GLLight {
	glm::vec4 position_type;
	glm::vec4 direction_intensity;
	glm::vec4 color;
	glm::vec4 attenuation;
	glm::vec4 spotSize;
};

enum LightType {
	DIRECTIONAL,
	POINT,
	SPOT
};

class Light : public SceneObject, public Subject, public Observer {
public:
	LightType type;
	glm::vec3 color = glm::vec3(1.0f, 1.0f, 1.0f);
	float intensity = 1.0f;
	glm::vec3 attenuation = glm::vec3(0.5f, 0.5f, 0.8f);
	glm::vec2 spotSize = glm::vec2(10.0f, 30.0f);
	bool changed = false;

	Light(LightType type, glm::vec3 color, float intensity);
	Light(LightType type, glm::vec3 color);
	Light(LightType type, float intensity);
	Light(LightType type);

	void updateObserver() override;

	GLLight toGLLight() const;
};

#endif