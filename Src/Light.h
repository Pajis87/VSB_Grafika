// This file was created by Pavel Brazda - BRA0241

#ifndef LIGHT_H
#define LIGHT_H

#include "SceneObject.h"
#include "includer.h"


struct GLLight {
	glm::vec4 position_type;
	glm::vec4 direction_intensity;
	glm::vec4 color_enabled;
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
	glm::vec3 color = glm::vec3(1.0f, 1.0f, 1.0f); // TODO: changing this could be done only by methods, that would also set changed
	float intensity = 1.0f;
	glm::vec3 attenuation = glm::vec3(0.3f, 0.3f, 0.7f);
	glm::vec2 spotSize = glm::vec2(10.0f, 30.0f);
	bool changed = false;
	bool enabled = true;

	Light(LightType type, glm::vec3 color, float intensity);
	Light(LightType type, glm::vec3 color);
	Light(LightType type, float intensity);
	Light(LightType type);

	void updateObserver() override;

	GLLight toGLLight() const;
};

#endif