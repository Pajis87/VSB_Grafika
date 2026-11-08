// This file was created by Pavel Brazda - BRA0241

#ifndef TRIANGLE_H
#define TRIANGLE_H

#include "../DrawableObject.h"
#include "../ShaderProgram.h"
#include "../Rotate.h"

class Triangle : public DrawableObject {
public:
	Triangle(Model* model, Material* material);

	void update() override;
private:
	float y_rotate_angle = 0.0f;
	Rotate* y_rotate_transform;
};

#endif