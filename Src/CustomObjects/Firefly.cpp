// This file was created by Pavel Brazda - BRA0241

#include "Firefly.h"

#include "../Helpers/Transforms/Scale.h"
#include "../Helpers/Transforms/TransformComposite.h"
#include "../Helpers/Transforms/Translate.h"

Firefly::Firefly(Model* model, Material* material) : DrawableObject(model, material) {
	auto* transform = new TransformComposite();
	transform->add(new Translate(glm::vec3(0, 0, 0)));
	transform->add(new Scale(glm::vec3(0.005f)));

	this->transform = transform;
}

void Firefly::update() {
	if (t >= 1.0f || t < 0.0f) {
		curve.setA(curve.getD());
		for (int i = 1; i <= 3; i++) {
			const float randomX = (rand() % 3000 - 1600) / 100.0f;
			const float randomY = (rand() % 200) / 100.0f;
			const float randomZ = (rand() % 3000 - 1600) / 100.0f;

			const auto position = glm::vec3(randomX, randomY, randomZ);
			curve.setByIndex(i, position);
		}
		t = 0.0f;
	}


	this->transform->modifyTranslate(0, curve.getValue(t), false);

	t += 0.2f / curve.getSpeed(t);
}