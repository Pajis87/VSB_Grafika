// This file was created by Pavel Brazda - BRA0241

#include "Moon.h"
#include "../Helpers/Transforms/TransformComposite.h"
#include "../Helpers/Transforms/Translate.h"
#include "../Helpers/Transforms/Scale.h"

Moon::Moon(Model* model, Material* material, Sun* sun, Earth* earth): DrawableObject(model, material) {
	this->sun = sun;
	this->earth = earth;

	auto* t = new TransformComposite();

	// Sun tilts
	t->add(new Rotate(sun->axis_tilt_angle_y, glm::vec3(0.0f, 0.0f, 1.0f)));
	t->add(new Rotate(sun->axis_tilt_angle_x, glm::vec3(1.0f, 0.0f, 0.0f)));

	// Earth orbit around Sun
	earth_orbit_rotation_transform = new Rotate(0.0f, glm::vec3(0.0f, 1.0f, 0.0f));
	t->add(earth_orbit_rotation_transform);

	t->add(new Translate(glm::vec3(0.7f, 0.0f, 0.0f)));

	// Inverse Earth orbit rotation to keep the axis tilt in the same direction
	inverse_earth_orbit_rotation_transform = new Rotate(0.0f, glm::vec3(0.0f, 1.0f, 0.0f));
	t->add(inverse_earth_orbit_rotation_transform);

	// Earth tilt
	t->add(new Rotate(earth->axis_tilt_angle, glm::vec3(1.0f, 0.0f, 0.0f)));

	// Earth orbit around Sun again to apply the orbit rotation after the tilt
	t->add(earth_orbit_rotation_transform);

	// Moon orbit around Earth
	orbit_rotation_transform = new Rotate(0.0f, glm::vec3(0.0f, 1.0f, 0.0f));
	t->add(orbit_rotation_transform);

	t->add(new Translate(glm::vec3(0.2f, 0.0f, 0.0f)));
	t->add(new Scale(glm::vec3(0.05f, 0.05f, 0.05f)));

	setTransform(t);
}


void Moon::update() {
	earth_orbit_rotation_transform->modifyRotate(earth->orbit_rotation_angle, false);
	inverse_earth_orbit_rotation_transform->modifyRotate(-earth->orbit_rotation_angle, false);
	
	orbit_rotation_angle += 5.0f;
	orbit_rotation_transform->modifyRotate(orbit_rotation_angle, false);
}