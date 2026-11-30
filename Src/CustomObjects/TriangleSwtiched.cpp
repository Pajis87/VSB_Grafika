// This file was created by Pavel Brazda - BRA0241

#include "../Helpers/Transforms/TransformComposite.h"
#include "TriangleSwitched.h"
#include "../Application.h"
#include "../Helpers/Transforms/Translate.h"


TriangleSwitched::TriangleSwitched(Model* model, Material* material) : DrawableObject(model, material) {
	auto* t = new TransformComposite();

	y_rotation_transform = new Rotate(0.0f, glm::vec3(0.0f, 0.0f, 1.0f));
	t->add(y_rotation_transform);

	t->add(new Translate(glm::vec3(1.0f, 0.0f, 0.0f)));

	this->transform = t;
}

void TriangleSwitched::update() {
	y_rotation_angle += 30.0f * Application::getInstance()->getDeltaTime(); // degrees per second
	y_rotation_transform->modifyRotate(y_rotation_angle, false);
}