// This file was created by Pavel Brazda - BRA0241

#include "Triangle.h"
#include "../Application.h"

#include "../Helpers/Transforms/TransformComposite.h"
#include "../Helpers/Transforms/Rotate.h"
#include "../Helpers/Transforms/Translate.h"

Triangle::Triangle(Model* model, Material* material) : DrawableObject(model, material) {
	auto* t = new TransformComposite();

	t->add(new Translate(glm::vec3(1.0f, 0.0f, 0.0f)));

	y_rotate_transform = new Rotate(0.0f, glm::vec3(0.0f, 0.0f, 1.0f));
	t->add(y_rotate_transform);

	this->transform = t;

}

void Triangle::update() {
	y_rotate_angle += 30.0f * Application::getInstance()->getDeltaTime(); // degrees per second
	y_rotate_transform->modifyRotate(y_rotate_angle, false);
}