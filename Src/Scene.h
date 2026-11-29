// This file was created by Pavel Brazda - BRA0241

#ifndef SCENE_H
#define SCENE_H

#include "includer.h"
#include "DrawableObject.h"
#include "Camera.h"
#include "Light.h"

class Scene : public Observer {
public:
	Scene();

	DrawableObject* skybox = nullptr;

	void addObject(DrawableObject* object);
	void removeObject(const DrawableObject* object);
	void addCamera(Camera* camera);
	void addLight(Light* light);

	Camera* getActiveCamera() const;
	void setActiveCamera(Camera* camera);

	void updateGameObjects() const;

	void setupLights() const;
	void updateLights(bool start = false);

	void startGameObjects() const;
	void draw();
	void draw_skybox() const;

	void updateObserver() override;
private:
	Camera* activeCamera = nullptr;
	std::vector<DrawableObject*> objects = std::vector<DrawableObject*>();
	std::vector<Camera*> cameras = std::vector<Camera*>();
	std::vector<Light*> lights = std::vector<Light*>();
	inline static GLuint lightsUbo = -1;
	std::array<GLLight, MAX_LIGHTS> gpuBuffer{};
	bool lightsChanged = false;

	std::vector<ShaderProgram*> shaderPrograms = std::vector<ShaderProgram*>();
};

#endif
