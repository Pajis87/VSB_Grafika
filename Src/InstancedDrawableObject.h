// This file was created by Pavel Brazda - BRA0241

#ifndef INSTANCED_DRAWABLE_OBJECT_H
#define INSTANCED_DRAWABLE_OBJECT_H

#include "includer.h"
#include "DrawableObject.h"
#include "Helpers/Observer.h"


class InstancedDrawableObject : public DrawableObject, public Observer {
public:
	InstancedDrawableObject(Model* model, Material* material, std::vector<TransformComponent*> instanceTransforms);
	~InstancedDrawableObject() override;

	void updateObserver() override;

	int getInstanceCount() const override;
protected:
	GLuint getInstanceVbo() override;
private:
	void updateMatrices();

	std::vector<TransformComponent*> instanceTransforms;
	std::vector<glm::mat4> matrices;
	GLuint instanceVbo = 0;
	bool transformChanged = true;
};

#endif