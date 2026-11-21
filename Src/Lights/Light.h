// This file was created by Pavel Brazda - BRA0241

#ifndef LIGHT_H
#define LIGHT_H

#include "SceneObject.h"
#include "../gl_includer.h"

class Light : public SceneObject {
public:
	glm::vec3 color = glm::vec3(1.0f, 1.0f, 1.0f);
	float intensity = 1.0f;
	float attenuation = 1.0f;

	Light(glm::vec3 color, float intensity);
	Light(glm::vec3 color);
	Light(float intensity);
};

#endif