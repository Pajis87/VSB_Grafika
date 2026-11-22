// This file was created by Pavel Brazda - BRA0241

#include "Scene.h"

Scene::Scene() {
	objects = std::vector<DrawableObject*>();

	if (lightsUbo == -1) {
		glGenBuffers(1, &lightsUbo);
		glBindBuffer(GL_UNIFORM_BUFFER, lightsUbo);
		glBufferData(GL_UNIFORM_BUFFER, sizeof(GLLight) * MAX_LIGHTS, nullptr, GL_DYNAMIC_DRAW);
		glBindBufferBase(GL_UNIFORM_BUFFER, 0, lightsUbo);
	}
}

/*void Scene::addObject(DrawableObject* object) {
	objects.push_back(object);
	auto program = object->material->getShaderProgram();
	if (std::find(this->shaderPrograms.begin(), this->shaderPrograms.end(), program) == this->shaderPrograms.end()) {
		this->shaderPrograms.push_back(program);
	}
	if (activeCamera == nullptr) return;
	object->setCamera(getActiveCamera());
}*/

void Scene::addObject(DrawableObject* object) {
	objects.push_back(object);

	auto program = object->material->getShaderProgram();

	if (std::find(this->shaderPrograms.begin(), this->shaderPrograms.end(), program) == this->shaderPrograms.end()) {
		this->shaderPrograms.push_back(program);
	}

	if (activeCamera != nullptr) {
		object->setCamera(getActiveCamera());
	}
}

void Scene::removeObject(DrawableObject* object) {
	auto it = std::find(objects.begin(), objects.end(), object);
	objects.erase(it);
}

void Scene::addCamera(Camera* camera) { // TODO: is this unused? remove!
	cameras.push_back(camera);
}

/*void Scene::addLight(Light *light) {
	if (lights.size() >= MAX_LIGHTS) return;

	size_t index = lights.size();
	lights.push_back(light);
	gpuBuffer[index] = lights[index]->toGLLight();

	for (ShaderProgram* program : this->shaderPrograms) {
		program->setVariable("numberOfLights", static_cast<int>(lights.size()));
		const GLuint id = program->shaderProgram;

		const GLuint blockIndex = glGetUniformBlockIndex(id, "LightBuffer");
		glUniformBlockBinding(id, blockIndex, 0);
	}
}*/
void Scene::addLight(Light* light) {
	if (lights.size() >= MAX_LIGHTS) return;

	const int index = lights.size();
	lights.push_back(light);
	gpuBuffer[index] = light->toGLLight();
	lightsChanged = true;
}

Camera* Scene::getActiveCamera() {
	if (activeCamera == nullptr) {
		printf("ERROR: No active camera"); // TODO: throw error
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

void Scene::setupLights() {
	for (ShaderProgram* program : this->shaderPrograms) {
		program->setVariable("numberOfLights", static_cast<int>(lights.size()));
		const GLuint id = program->shaderProgram;
		const GLuint blockIndex = glGetUniformBlockIndex(id, "LightBuffer");
		if (blockIndex != GL_INVALID_INDEX) {
			glUniformBlockBinding(id, blockIndex, 0);
			program->setVariable("numberOfLights", static_cast<int>(lights.size()));
		}
	}
}

void Scene::updateLights(const bool start) {
	if (!start && !lightsChanged) return;

	glBindBuffer(GL_UNIFORM_BUFFER, lightsUbo);
	glBufferSubData(
		GL_UNIFORM_BUFFER,
		0,
		sizeof(GLLight) * lights.size(),
		gpuBuffer.data()
	);
	lightsChanged = false;
}

void Scene::startGameObjects() {
	for (DrawableObject* object : objects) {
		object->start();
	}
}

void Scene::draw() {
	updateLights();
	for (DrawableObject* object : objects) {
		glStencilFunc(GL_ALWAYS, object->getID(), 0xFF);
		object->draw();
	}
}


void Scene::draw_skybox() {
	if (this->skybox == nullptr) return;
	this->skybox->draw();
}


void Scene::updateObserver() {
	for (int i = 0; i < this->lights.size(); i++) {
		if (!lights[i]->changed) continue;

		gpuBuffer[i] = lights[i]->toGLLight();
		lights[i]->changed = false;
		lightsChanged = true;
	}
}
