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
		movement[0] = movement[3];
		for (int i = 1; i <= 3; i++) {
			const float randomX = (rand() % 3000 - 1600) / 100.0f;
			const float randomY = (rand() % 200) / 100.0f;
			const float randomZ = (rand() % 3000 - 1600) / 100.0f;

			movement[i][0] = randomX;
			movement[i][1] = randomY;
			movement[i][2] = randomZ;
		}
		t = 0.0f;
	}

	float distance = glm::distance(glm::vec3(movement[0][0], movement[0][1], movement[0][2]), glm::vec3(movement[1][0], movement[1][1], movement[1][2]))
		+ glm::distance(glm::vec3(movement[1][0], movement[1][1], movement[1][2]), glm::vec3(movement[2][0], movement[2][1], movement[2][2]))
		+ glm::distance(glm::vec3(movement[2][0], movement[2][1], movement[2][2]), glm::vec3(movement[3][0], movement[3][1], movement[3][2]));
	if (distance > 0.001f) {
		t += static_cast<float>(0.05 / distance);
		t = glm::clamp(t, 0.0f, 1.0f);
	} else {
		t = 1.0f;
	}



	glm::mat4 A = glm::mat4(
		glm::vec4(-1.0, 3.0, -3.0, 1.0),
		glm::vec4(3.0, -6.0, 3.0, 0),
		glm::vec4(-3.0, 3.0, 0, 0),
		glm::vec4(1, 0, 0, 0)
	);

	glm::vec4 parameters = glm::vec4(t * t * t, t * t, t, 1.0f);
	this->transform->modifyTranslate(0, parameters * A * glm::transpose(movement), false);
}