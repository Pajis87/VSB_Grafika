// This file was created by Pavel Brazda - BRA0241

#ifndef OBJECT_MANAGER_H
#define OBJECT_MANAGER_H

#include "../gl_includer.h"
#include "ModelManager.h"
#include "MaterialManager.h"
#include "../DrawableObject.h"

class ObjectManager {
public:
	ObjectManager() = default;
	ObjectManager(ModelManager* modelManager, MaterialManager* materialManager);
	DrawableObject* getObject(const std::string& name);
	DrawableObject* addObject(const std::string& name, std::unique_ptr<DrawableObject> object);

	void setupObjects();
private:
	ModelManager* modelManager;
	MaterialManager* materialManager;
	std::map<std::string, std::unique_ptr<DrawableObject>> objects;
};

#endif