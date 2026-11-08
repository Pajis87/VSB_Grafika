// This file was created by Pavel Brazda - BRA0241
/*
#include "Superman.h"
#include "../Rotate.h"
#include "../Scale.h"
#include "../Translate.h"

Superman::Superman(Model* model, ShaderProgram* shaderProgram): DrawableObject(model, shaderProgram) {
	transform.add(new Rotation(25, glm::vec3(0.0f, 0.0f, 1.0f)));
	transform.add(new Rotation(25, glm::vec3(1.0f, 0.0f, 0.0f)));

	// Earth orbit around Sun
	orbit_rotation_transform = new Rotation(0.0f, glm::vec3(0.0f, 1.0f, 0.0f));
	transform.add(orbit_rotation_transform);

	transform.add(new Translation(glm::vec3(0.7f, 0.0f, 0.0f)));


	transform.add(new Scale(glm::vec3(0.1f, 0.1f, 0.1f)));
}


void Superman::update() {
	orbit_rotation_angle -= 0.8f;
	orbit_rotation_transform->setAngle(orbit_rotation_angle);
}*/