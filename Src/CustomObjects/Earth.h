// This file was created by Pavel Brazda - BRA0241

#ifndef EARTH_H
#define EARTH_H

#include "../DrawableObject.h"
#include "../Helpers/Transforms/Rotate.h"
#include "Sun.h"

class Earth : public DrawableObject {
public:
	float axis_tilt_angle;
	float orbit_rotation_angle = 0.0f;

	Earth(Model* model, Material* material, Sun* sun, float axis_tilt_angle);
	void update() override;
private:
	Sun* sun;
	float axis_rotation_angle = 0.0f;
	Rotate* axis_rotation_transform;
	Rotate* orbit_rotation_transform;
	Rotate* inverse_orbit_rotation_transform;
};

#endif