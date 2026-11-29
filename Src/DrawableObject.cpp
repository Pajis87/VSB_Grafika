// This file was created by Pavel Brazda - BRA0241

#include "DrawableObject.h"

DrawableObject::DrawableObject(Model* model, Material* material) {
	this->model = model;
	this->material = material;
}

DrawableObject::DrawableObject(Model* model, Material* material, const int id) {
	this->model = model;
	this->material = material;
	this->id = id;
}

void DrawableObject::setMaterial(Material *material) {
	this->material = material;
}


void DrawableObject::setCamera(Camera* camera) const {
	this->material->getShaderProgram()->setCamera(camera);
}

void DrawableObject::draw() {
	this->material->getShaderProgram()->setVariable("modelMatrix", transform->getMatrix());

	this->material->use();
	model->draw(getInstanceVbo(), getInstanceCount()); // TODO: look into this
	glUseProgram(0);
}

int DrawableObject::getInstanceCount() const {
	return 1;
}

GLuint DrawableObject::getInstanceVbo() {
	return getIdentityInstanceVbo();
}

GLuint DrawableObject::getIdentityInstanceVbo() {
	static GLuint identityVbo = 0;
	if (identityVbo == 0) {
		const glm::mat4 identity(1.0f);
		glGenBuffers(1, &identityVbo);
		glBindBuffer(GL_ARRAY_BUFFER, identityVbo);
		glBufferData(GL_ARRAY_BUFFER, sizeof(glm::mat4), &identity, GL_STATIC_DRAW);
	}
	return identityVbo;
}

int DrawableObject::getID() const {
	return this->id;
}
