// This file was created by Pavel Brazda - BRA0241

#ifndef MOVING_SUPERMAN_H
#define MOVING_SUPERMAN_H

#include "../DrawableObject.h"
#include "../Helpers/Transforms/Translate.h"
#include "../Helpers/Transforms/Rotate.h"

class MovingSuperman : public DrawableObject {
public:
	MovingSuperman(Model* model, Material* material, glm::vec3 pointA, glm::vec3 pointB, int id);

	void update() override;
private:
	glm::vec3 pointA = glm::vec3(0.0f, 0.0f, 0.0f);
	glm::vec3 pointB = glm::vec3(0.0f, 0.0f, 0.0f);
	glm::vec3 direction = glm::vec3(0.0f, 0.0f, 0.0f);
	glm::vec3 currentPos = glm::vec3(0.0f, 0.0f, 0.0f);
	float position = 0.0f;

	Translate* translate;
	Rotate* yawRotate;
	Rotate* pitchRotate;
};

#endif