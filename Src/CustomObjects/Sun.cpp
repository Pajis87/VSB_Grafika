// This file was created by Pavel Brazda - BRA0241

#include "Sun.h"

#include "../Helpers/Transforms/TransformComposite.h"
#include "../Helpers/Transforms/Scale.h"

Sun::Sun(Model* model, Material* material, float axis_tilt_angle_y, float axis_tilt_angle_x): DrawableObject(model, material) {
	auto* t = new TransformComposite();

	// The Earth needs to read this
	this->axis_tilt_angle_y = axis_tilt_angle_y;
	this->axis_tilt_angle_x = axis_tilt_angle_x;



	t->add(new Rotate(axis_tilt_angle_y, glm::vec3(0.0f, 0.0f, 1.0f)));
	t->add(new Rotate(axis_tilt_angle_x, glm::vec3(1.0f, 0.0f, 0.0f)));

	axis_rotation_transform = new Rotate(0.0f, glm::vec3(0.0f, 1.0f, 0.0f));
	t->add(axis_rotation_transform);
	t->add(new Scale(glm::vec3(0.2f, 0.2f, 0.2f)));

	setTransform(t);
}

void Sun::update() {
	axis_rotation_angle += 4.0f;
	axis_rotation_transform->modifyRotate(axis_rotation_angle, false);
}