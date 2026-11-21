// This file was created by Pavel Brazda - BRA0241

#include "Scene.h"

Scene::Scene() {
	objects = std::vector<DrawableObject*>();
}

void Scene::addObject(DrawableObject* object) {
	objects.push_back(object);
	if (activeCamera == nullptr) return;
	object->setCamera(getActiveCamera());
}
void Scene::removeObject(DrawableObject* object) {
	auto it = std::find(objects.begin(), objects.end(), object);
	objects.erase(it);
}

void Scene::addCamera(Camera* camera) {
	cameras.push_back(camera);
}

Camera* Scene::getActiveCamera() {
	if (activeCamera == nullptr) {
		printf("ERROR: No active camera");
		exit(EXIT_FAILURE);
	}
	return activeCamera;
}

void Scene::setActiveCamera(Camera* camera) {
	activeCamera = camera;
	for (DrawableObject* object : objects) {
		object->setCamera(camera);
	}
	if (this->skybox == nullptr) return;
	this->skybox->setCamera(camera);
}

void Scene::updateGameObjects() {
	for (DrawableObject* object : objects) {
		object->update();
	}	
}

void Scene::startGameObjects() {
	for (DrawableObject* object : objects) {
		object->start();
	}
}

void Scene::draw() {
	for (DrawableObject* object : objects) {
		glStencilFunc(GL_ALWAYS, object->getID(), 0xFF);
		object->draw();
	}
}


void Scene::draw_skybox() {
	if (this->skybox == nullptr) return;
	this->skybox->draw();
}
