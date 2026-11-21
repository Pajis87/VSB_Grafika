// This file was created by Pavel Brazda - BRA0241

#ifndef LIGHT_H
#define LIGHT_H

#include "../gl_includer.h"

class Light {
public:
	glm::vec3 position;
	glm::vec3 direction;
	glm::vec3 color;
	float intensity;

	Light(glm::vec3 position, glm::vec3 direction, glm::vec3 color, float intensity);
	Light(glm::vec3 position, glm::vec3 color, float intensity);
	Light(glm::vec3 position, float intensity);
	Light(glm::vec3 position);
protected:
};

#endif