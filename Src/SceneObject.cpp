// This file was created by Pavel Brazda - BRA0241

#include "SceneObject.h"

TransformComponent* SceneObject::getTransform() {
    return this->transform;
}

void SceneObject::setTransform(TransformComponent* transform) {
    this->transform = transform;
}

void SceneObject::start() {}
void SceneObject::update() {}