// This file was created by Pavel Brazda - BRA0241

#include "Wheel.h"
#include "../Application.h"

#include "../Helpers/Transforms/TransformComposite.h"
#include "../Helpers/Transforms/Rotate.h"

Wheel::Wheel(Model* model, Material* material, TransformComponent* parent, const float speed) : DrawableObject(model, material) {
	this->speed = speed;
	auto* t = new TransformComposite();

	if (parent != nullptr) {
		t->add(parent);
	}

	rotate_transform = new Rotate(0.0f, glm::vec3(1.0f, 0.0f, 0.0f));
	t->add(rotate_transform);

	this->transform = t;
}

void Wheel::update() {
	rotate_angle += speed * Application::getInstance()->getDeltaTime();
	rotate_transform->modifyRotate(rotate_angle, false);
}