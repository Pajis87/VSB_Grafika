// This file was created by Pavel Brazda - BRA0241

#include "DrawableObject.h"

DrawableObject::DrawableObject(Model* model, Material* material) {
	this->model = model;
	this->material = material;
}

DrawableObject::DrawableObject(Model* model, Material* material, int id) {
	this->model = model;
	this->material = material;
	this->id = id;
}

Transform& DrawableObject::getTransform() {
	return transform;
}

void DrawableObject::setShaderProgram(Material *material) {
	this->material = material;
}


void DrawableObject::setCamera(Camera* camera) {
	this->material->getShaderProgram()->setCamera(camera);
}

void DrawableObject::draw() {
	this->material->getShaderProgram()->setVariable("modelMatrix", transform.getMatrix());

	this->material->use();
	model->draw();
	glUseProgram(0);
}

int DrawableObject::getID() {
	return this->id;
}


void DrawableObject::start() {}
void DrawableObject::update() {}
