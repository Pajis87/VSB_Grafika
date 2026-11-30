// This file was created by Pavel Brazda - BRA0241

#include "Firefly.h"
#include "../Application.h"

#include "../Helpers/Transforms/Scale.h"
#include "../Helpers/Transforms/TransformComposite.h"
#include "../Helpers/Transforms/Translate.h"

Firefly::Firefly(Model* model, Material* material) : DrawableObject(model, material) {
	auto *transform = new TransformComposite();
	transform->add(new Translate(glm::vec3(0, 0, 0)));
	transform->add(new Scale(glm::vec3(0.005f)));

	this->transform = transform;

	auto curveTransforms = std::vector<TransformComponent *>();
	for (int i = 0; i < 4; i++) {
		curveTransforms.push_back(new Translate(glm::vec3(0, 0, 0)));
	}
	this->curve = new CubicBezierCurve(curveTransforms);
}

void Firefly::update() {
	if (t >= 1.0f || t < 0.0f) {
		curve->getByIndex(0)->modifyTranslate(curve->getByIndex(3)->getPosition(), false);
		for (int i = 1; i <= 3; i++) {
			const float randomX = (rand() % 3000 - 1600) / 100.0f;
			const float randomY = (rand() % 200) / 100.0f;
			const float randomZ = (rand() % 3000 - 1600) / 100.0f;

			const auto position = glm::vec3(randomX, randomY, randomZ);
			curve->getByIndex(i)->modifyTranslate(position, false);
		}
		t = 0.0f;
	}


	this->transform->modifyTranslate(0, curve->getValue(t), false);

	const float speed = 3.0f; // units per second
	t += speed * Application::getInstance()->getDeltaTime() / curve->getSpeed(t);
}
