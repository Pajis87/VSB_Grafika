// This file was created by Pavel Brazda - BRA0241

#ifndef MOON_H
#define MOON_H

#include "../DrawableObject.h"
#include "../Helpers/Transforms/Rotate.h"
#include "Sun.h"
#include "Earth.h"

class Moon : public DrawableObject {
public:
	Moon(Model* model, Material* material, Sun* sun, Earth* earth);

	void update() override;
private:
	Sun* sun;
	Earth* earth;
	float axis_rotation_angle = 0.0f;
	float orbit_rotation_angle = 0.0f;
	Rotate* orbit_rotation_transform;
	Rotate* earth_orbit_rotation_transform;
	Rotate* inverse_earth_orbit_rotation_transform;
};

#endif