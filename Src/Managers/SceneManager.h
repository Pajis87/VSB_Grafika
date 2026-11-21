// This file was created by Pavel Brazda - BRA0241

#ifndef SCENE_MANAGER_H
#define SCENE_MANAGER_H

#include "../gl_includer.h"
#include "../Scene.h"
#include "ObjectManager.h"

class SceneManager {
public:
	SceneManager() = default;
	SceneManager(ObjectManager* objectManager);
	void setActiveScene(const std::string& name);
	Scene* getActiveScene();
	Scene* getScene(const std::string& name);
	Scene* addScene(const std::string& name, std::unique_ptr<Scene> scene);

	void setupScenes();
private:
	ObjectManager* objectManager;

	Scene* activeScene;
	std::map<std::string, std::unique_ptr<Scene>> scenes;
};

#endif