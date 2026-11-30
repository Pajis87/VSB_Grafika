// This file was created by Pavel Brazda - BRA0241

#ifndef FIREFLY_H
#define FIREFLY_H

#include "../DrawableObject.h"
#include "../Helpers/CubicBezierCurve.h"

class Firefly : public DrawableObject {
public:
	Firefly(Model* model, Material* material);

	void update() override;
private:
	float t = -1.0f;
	CubicBezierCurve* curve;
};

#endif