// This file was created by Pavel Brazda - BRA0241

#ifndef REFLECTOR_H
#define REFLECTOR_H

#include "../DrawableObject.h"
#include "../Helpers/Transforms/Translate.h"

class Reflector : public DrawableObject {
public:
	Reflector(Model* model, Material* material, int index);

	void update() override;
private:
	float t = -1.0f;
	glm::vec3 rotA = glm::vec3(0, 0, 0);
	glm::vec3 rotB = glm::vec3(0, 0, 0);
};

#endif