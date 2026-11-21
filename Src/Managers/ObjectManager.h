// This file was created by Pavel Brazda - BRA0241

#ifndef OBJECT_MANAGER_H
#define OBJECT_MANAGER_H

#include "../Light.h"
#include "../includer.h"
#include "ModelManager.h"
#include "MaterialManager.h"
#include "../DrawableObject.h"

class ObjectManager {
public:
	ObjectManager() = default;
	ObjectManager(ModelManager* modelManager, MaterialManager* materialManager);

	DrawableObject* getObject(const std::string& name);
	DrawableObject* addObject(const std::string& name, std::unique_ptr<DrawableObject> object);

	Camera* getCamera(const std::string& name);
	Camera* addCamera(const std::string& name, std::unique_ptr<Camera> camera);

	Light* getLight(const std::string& name);
	Light* addLight(const std::string& name, std::unique_ptr<Light> light);


	void setupObjects();
private:
	ModelManager* modelManager;
	MaterialManager* materialManager;
	std::map<std::string, std::unique_ptr<DrawableObject>> objects;
	std::map<std::string, std::unique_ptr<Camera>> cameras;
	std::map<std::string, std::unique_ptr<Light>> lights;
};

#endif