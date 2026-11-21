// This file was created by Pavel Brazda - BRA0241

#include "Light.h"

Light::Light(const glm::vec3 color, const float intensity) {
	this->color = color;
	this->intensity = intensity;
}
Light::Light(const glm::vec3 color) {
	this->color = color;
}
Light::Light(const float intensity) {
	this->intensity = intensity;
}
