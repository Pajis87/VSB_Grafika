// This file was created by Pavel Brazda - BRA0241

#include "InstancedDrawableObject.h"

#include <utility>

InstancedDrawableObject::InstancedDrawableObject(Model* model, Material* material, std::vector<TransformComponent*> instanceTransforms)
	: DrawableObject(model, material) {
	this->instanceTransforms = std::move(instanceTransforms);
	glGenBuffers(1, &instanceVbo);
	for (TransformComponent* instanceTransform : this->instanceTransforms) {
		instanceTransform->attach(this);
	}
}

InstancedDrawableObject::~InstancedDrawableObject() {
	for (TransformComponent* instanceTransform : instanceTransforms) {
		instanceTransform->detach(this);
	}
	glDeleteBuffers(1, &instanceVbo);
}

void InstancedDrawableObject::updateObserver() {
	transformChanged = true;
}

int InstancedDrawableObject::getInstanceCount() const {
	return static_cast<int>(instanceTransforms.size());
}

void InstancedDrawableObject::updateMatrices() {
	matrices.clear();
	for (TransformComponent* instanceTransform : instanceTransforms) {
		matrices.push_back(instanceTransform->getMatrix());
	}
	glBindBuffer(GL_ARRAY_BUFFER, instanceVbo);
	glBufferData(GL_ARRAY_BUFFER, static_cast<GLsizeiptr>(matrices.size() * sizeof(glm::mat4)), matrices.data(), GL_DYNAMIC_DRAW);
	transformChanged = false;
}

GLuint InstancedDrawableObject::getInstanceVbo() {
	if (transformChanged) {
		updateMatrices();
	}
	return instanceVbo;
}