// This file was created by Pavel Brazda - BRA0241


#include "Light.h"


Light::Light(glm::vec3 position, glm::vec3 direction, glm::vec3 color, float intensity) {
	this->position = position;
	this->direction = direction;
	this->color = color;
	this->intensity = intensity;
}

Light::Light(glm::vec3 position, glm::vec3 color, float intensity) {
	this->position = position;
	this->direction = glm::vec3(0.0f);
	this->color = color;
	this->intensity = intensity;
}

Light::Light(glm::vec3 position, float intensity) {
	this->position = position;
	this->direction = glm::vec3(0.0f);
	this->color = glm::vec3(1.0f, 1.0f, 1.0f);
	this->intensity = intensity;
}

Light::Light(glm::vec3 position) {
	this->position = position;
	this->direction = glm::vec3(0.0f);
	this->color = glm::vec3(1.0f, 1.0f, 1.0f);
	this->intensity = 1.0f;
}