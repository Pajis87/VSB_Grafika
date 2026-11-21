// This file was created by Pavel Brazda - BRA0241

#ifndef SCENE_MANAGER_H
#define SCENE_MANAGER_H

#include "gl_includer.h"
#include "Scene.h"
#include "Managers/ObjectManager.h"
#include "Managers/CameraManager.h"

class SceneManager {
public:
	SceneManager() = default;
	SceneManager(ObjectManager* objectManager, CameraManager* cameraManager);
	void setActiveScene(const std::string& name);
	Scene* getActiveScene();
	Scene* getScene(const std::string& name);
	Scene* addScene(const std::string& name, std::unique_ptr<Scene> scene);

	void setupScenes();
private:
	ObjectManager* objectManager;
	CameraManager* cameraManager;

	Scene* activeScene;
	std::map<std::string, std::unique_ptr<Scene>> scenes;
};

#endif