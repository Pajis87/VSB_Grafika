// This file was created by Pavel Brazda - BRA0241

#ifndef DIRECTIONAL_LIGHT_H
#define DIRECTIONAL_LIGHT_H

#include "Light.h"
#include "../gl_includer.h"

class DirectionalLight : public Light {
public:
	DirectionalLight(glm::vec3 color, float intensity);
	DirectionalLight(glm::vec3 color);
	DirectionalLight(float intensity);
};

#endif