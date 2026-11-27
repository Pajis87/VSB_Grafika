// This file was created by Pavel Brazda - BRA0241

#ifndef TRIANGLE_SWITCHED_H
#define TRIANGLE_SWITCHED_H

#include "../DrawableObject.h"
#include "../Materials//Material.h"
#include "../Helpers/Transforms/Rotate.h"

class TriangleSwitched : public DrawableObject {
public:
	TriangleSwitched(Model* model,  Material* material);

	void update() override;
private:
	float y_rotation_angle = 0.0f;
	Rotate* y_rotation_transform;
};

#endif