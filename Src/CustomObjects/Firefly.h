// This file was created by Pavel Brazda - BRA0241

#ifndef FIREFLY_H
#define FIREFLY_H

#include "../DrawableObject.h"
#include "../Translate.h"

class Firefly : public DrawableObject {
public:
	Firefly(Model* model, Material* material);

	void update() override;
private:
	float t = -1.0f;
	glm::vec3 pointA = glm::vec3(0, 0, 0);
	glm::vec3 pointB = glm::vec3(0, 0, 0);
};

#endif