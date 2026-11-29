// This file was created by Pavel Brazda - BRA0241

#include "Earth.h"
#include "../Helpers/Transforms/TransformComposite.h"
#include "../Helpers/Transforms/Translate.h"
#include "../Helpers/Transforms/Scale.h"

Earth::Earth(Model* model, Material* material, Sun* sun, float axis_tilt_angle): DrawableObject(model, material) {
	this->sun = sun;
	this->axis_tilt_angle = axis_tilt_angle;

	auto* t = new TransformComposite();

	// Sun tilts
	t->add(new Rotate(sun->axis_tilt_angle_y, glm::vec3(0.0f, 0.0f, 1.0f)));
	t->add(new Rotate(sun->axis_tilt_angle_x, glm::vec3(1.0f, 0.0f, 0.0f)));

	// Earth orbit around Sun
	orbit_rotation_transform = new Rotate(0.0f, glm::vec3(0.0f, 1.0f, 0.0f));
	t->add(orbit_rotation_transform);

	t->add(new Translate(glm::vec3(0.7f, 0.0f, 0.0f)));

	// Inverse Earth orbit rotation to keep the axis tilt in the same direction
	inverse_orbit_rotation_transform = new Rotate(0.0f, glm::vec3(0.0f, 1.0f, 0.0f));
	t->add(inverse_orbit_rotation_transform);

	// Earth tilt
	t->add(new Rotate(axis_tilt_angle, glm::vec3(1.0f, 0.0f, 0.0f)));

	// Earth orbit around Sun again to apply the orbit rotation after the tilt
	t->add(orbit_rotation_transform);

	// Earth rotation around its own axis
	axis_rotation_transform = new Rotate(0.0f, glm::vec3(0.0f, 1.0f, 0.0f));
	t->add(axis_rotation_transform);


	t->add(new Scale(glm::vec3(0.1f, 0.1f, 0.1f)));

	setTransform(t);
}


void Earth::update() {
	orbit_rotation_angle += 0.8f;
	orbit_rotation_transform->modifyRotate(orbit_rotation_angle, false);
	inverse_orbit_rotation_transform->modifyRotate(-orbit_rotation_angle, false);

	axis_rotation_angle += 20.0f;
	axis_rotation_transform->modifyRotate(axis_rotation_angle, false);
}