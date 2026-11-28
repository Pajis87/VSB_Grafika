// This file was created by Pavel Brazda - BRA0241

#ifndef CAR_H
#define CAR_H

#include "../DrawableObject.h"
#include "Helpers/SplineCurve.h"

class Car : public DrawableObject {
public:
	Car(Model* model, Material* material, int curveSegmentCount, std::vector<TransformComponent*> curveTransforms);

	void update() override;
private:
	float t = 0.0f;
	SplineCurve* curve;
};

#endif