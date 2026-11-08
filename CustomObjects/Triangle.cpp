// This file was created by Pavel Brazda - BRA0241

#include "Triangle.h"
#include "../Rotate.h"
#include "../Translate.h"

Triangle::Triangle(Model* model, Material* material) : DrawableObject(model, material) {
	getTransform().add(std::make_unique<Translate>(glm::vec3(0.4f, 0.0f, 0.0f)));
	y_rotate_transform = static_cast<Rotate*>(getTransform().add(std::make_unique<Rotate>(0.0f, glm::vec3(0.0f, 0.0f, 1.0f))));
}

void Triangle::update() {
	y_rotate_angle += 0.5f;
	y_rotate_transform->setAngle(y_rotate_angle);
}