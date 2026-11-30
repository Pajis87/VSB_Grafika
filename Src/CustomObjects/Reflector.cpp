// This file was created by Pavel Brazda - BRA0241

#include "Reflector.h"
#include "../Application.h"

#include "../Helpers/Transforms/Scale.h"
#include "../Helpers/Transforms/TransformComposite.h"
#include "../Helpers/Transforms/Rotate.h"
#include "../Helpers/Transforms/Translate.h"

Reflector::Reflector(Model* model, Material* material, const int index) : DrawableObject(model, material) {
	auto* lightTransform = new TransformComposite();
	lightTransform->add(new Translate(glm::vec3(index - 4, 5.3f, 7.5)));

	lightTransform->add(new Rotate(0, glm::vec3(0, 1, 0)));
	lightTransform->add(new Rotate(0, glm::vec3(1, 0, 0)));

	this->setTransform(lightTransform);
}

void Reflector::update() {
	if (t >= 1.0f || t < 0.0f) {
		const float randomPitch = (rand() % 7000 - 9000) / 100.0f;
		const float randomYaw   = (rand() % 18000 - 9000) / 100.0f;

		rotA = rotB;
		rotB = glm::vec3(randomPitch, randomYaw, 0.0f);
		t = 0.0f;
	}

	const glm::vec3 delta = glm::mod(rotB - rotA + 180.0f, 360.0f) - 180.0f;
	float angleDistance = glm::length(delta);

	if (angleDistance > 0.001f) {
		const float angularSpeed = 90.0f; // degrees per second
		t += angularSpeed * Application::getInstance()->getDeltaTime() / angleDistance;
		t = glm::clamp(t, 0.0f, 1.0f);
	} else {
		t = 1.0f;
	}

	glm::vec3 currentRot = rotA + t * delta;
	this->transform->modifyRotate(1, currentRot.y, false);
	this->transform->modifyRotate(2, currentRot.x, false);
}