// This file was created by Pavel Brazda - BRA0241

#include "Car.h"

#include "../Helpers/Transforms/Scale.h"
#include "../Helpers/Transforms/TransformComposite.h"
#include "../Helpers/Transforms/Translate.h"

Car::Car(Model* model, Material* material, const int curveSegmentCount, std::vector<TransformComponent*> curveTransforms) : DrawableObject(model, material) {
	auto *transform = new TransformComposite();
	transform->add(new Translate(glm::vec3(0, 0, 0)));
	transform->add(new Scale(glm::vec3(0.005f)));

	this->transform = transform;

	this->curve = new SplineCurve(curveSegmentCount, curveTransforms);
	this->transform->modifyTranslate(0, curve->getValue(t), false);
}

void Car::update() {
	if (t >= static_cast<float>(curve->getSegmentCount())) {
		t = 0.0f;
	}

	this->transform->modifyTranslate(curve->getValue(t), false);

	t += 0.2f / curve->getSpeed(t);
}
