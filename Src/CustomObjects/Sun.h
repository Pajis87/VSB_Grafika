// This file was created by Pavel Brazda - BRA0241
#ifndef SUN_H
#define SUN_H

#include "../DrawableObject.h"
#include "../Helpers/Transforms/Rotate.h"

class Sun : public DrawableObject {
public:
	float axis_tilt_angle_y;
	float axis_tilt_angle_x;

	Sun(Model* model, Material* material, float axis_tilt_angle_y, float axis_tilt_angle_x);
	void update() override;

private:
	float axis_rotation_angle = 0.0f;
	Rotate* axis_rotation_transform;
};

#endif