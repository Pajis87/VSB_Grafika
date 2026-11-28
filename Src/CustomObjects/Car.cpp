// This file was created by Pavel Brazda - BRA0241

#include "Car.h"

#include "../Helpers/Transforms/Scale.h"
#include "../Helpers/Transforms/TransformComposite.h"
#include "../Helpers/Transforms/Translate.h"
#include "../Helpers/Transforms/Rotate.h"

Car::Car(Model* model, Material* material, const int curveSegmentCount, std::vector<TransformComponent*> curveTransforms) : DrawableObject(model, material) {
	auto *transform = new TransformComposite();
	transform->add(new Translate(glm::vec3(0, 0, 0)));
	transform->add(new Rotate(0.0f, glm::vec3(0.0f, 1.0f, 0.0f)));
	transform->add(new Rotate(0.0f, glm::vec3(0.0f, 0.0f, 1.0f)));

	this->setTransform(transform);

	this->curve = new SplineCurve(curveSegmentCount, curveTransforms, Continuity::C1);
	this->transform->modifyTranslate(0, curve->getValue(t), false);
}

void Car::update() {
	if (t >= static_cast<float>(curve->getSegmentCount())) {
		t = 0.0f;
	}

	const glm::vec3 direction = curve->getDirection(t);
	const float yaw = glm::degrees(std::atan2(direction.x, direction.z));
	const float pitch = glm::degrees(std::atan2(direction.y, glm::length(glm::vec2(direction.x, direction.z))));

	this->transform->modifyTranslate(0, curve->getValue(t), false);
	this->transform->modifyRotate(1, yaw, false);
	this->transform->modifyRotate(2, pitch, false);

	t += 0.03f / curve->getSpeed(t);
}
