// This file was created by Pavel Brazda - BRA0241

#ifndef WHEEL_H
#define WHEEL_H

#include "../DrawableObject.h"
#include "../Helpers/Transforms/Rotate.h"

class Wheel : public DrawableObject {
public:
	Wheel(Model* model, Material* material, TransformComponent* parent, float speed);

	void update() override;
private:
	float rotate_angle = 0.0f;
	float speed;
	Rotate* rotate_transform;
};

#endif