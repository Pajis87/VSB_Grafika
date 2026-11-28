// This file was created by Pavel Brazda - BRA0241

#include "Car.h"
#include "Application.h"

#include "../Helpers/Transforms/Scale.h"
#include "../Helpers/Transforms/TransformComposite.h"
#include "../Helpers/Transforms/Translate.h"
#include "../Helpers/Transforms/Rotate.h"

Car::Car(Model* model, Material* material, SplineCurve* curve) : DrawableObject(model, material) {
	auto *transform = new TransformComposite();
	transform->add(new Translate(glm::vec3(0, 0, 0)));
	transform->add(new Rotate(0.0f, glm::vec3(0.0f, 1.0f, 0.0f)));
	transform->add(new Rotate(0.0f, glm::vec3(1.0f, 0.0f, 0.0f))); // pitch around the model's side axis (model faces +Z)

	this->setTransform(transform);

	this->curve = curve;
	this->transform->modifyTranslate(0, curve->getValue(t), false);
}

void Car::update() {
	if (t >= static_cast<float>(curve->getSegmentCount())) {
		t = 0.0f;
	}

	const glm::vec3 direction = curve->getDirection(t); // TODO: Look into this
	const float yaw = glm::degrees(std::atan2(direction.x, direction.z));
	const float pitch = glm::degrees(std::atan2(direction.y, glm::length(glm::vec2(direction.x, direction.z))));

	this->transform->modifyTranslate(0, curve->getValue(t), false);
	this->transform->modifyRotate(1, yaw, false);
	// Positive rotation around X tilts +Z downwards, so negate to point the nose up when climbing
	this->transform->modifyRotate(2, -pitch, false);

	const float speed = 1.8f; // units per second
	t += speed * Application::getInstance()->getDeltaTime() / curve->getSpeed(t);
}
