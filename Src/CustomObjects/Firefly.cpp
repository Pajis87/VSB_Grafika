// This file was created by Pavel Brazda - BRA0241

#include "Firefly.h"

#include "../Scale.h"
#include "../TransformComposite.h"
#include "../Translate.h"

Firefly::Firefly(Model* model, Material* material) : DrawableObject(model, material) {
	auto* transform = new TransformComposite();
	transform->add(new Translate(glm::vec3(0, 0, 0)));
	transform->add(new Scale(glm::vec3(0.005f)));

	this->transform = transform;
}

void Firefly::update() {
	if (t >= 1.0f || t < 0.0f) {
		const float randomX = (rand() % 3000 - 1600) / 100.0f;
		const float randomY = (rand() % 200) / 100.0f;
		const float randomZ = (rand() % 3000 - 1600) / 100.0f;

		pointA = pointB;
        pointB = glm::vec3(randomX, randomY, randomZ);
		t = 0.0f;
	}

	float distance = glm::distance(pointA, pointB);
	if (distance > 0.001f) {
		t += static_cast<float>(0.05 / distance);
		t = glm::clamp(t, 0.0f, 1.0f);
	} else {
		t = 1.0f;
	}

	this->transform->modifyTranslate(0, pointA + t * (pointB - pointA), false);
}