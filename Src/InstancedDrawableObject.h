// This file was created by Pavel Brazda - BRA0241

#ifndef INSTANCED_DRAWABLE_OBJECT_H
#define INSTANCED_DRAWABLE_OBJECT_H

#include "includer.h"
#include "DrawableObject.h"
#include "Helpers/Observer.h"

// Draws the same model once per instance transform with a single glDrawArraysInstanced call.
// The object's own transform (SceneObject::transform) acts as a parent of all instances.
// Drawing itself is shared with DrawableObject, this class only provides its own instance buffer.
class InstancedDrawableObject : public DrawableObject, public Observer {
public:
	InstancedDrawableObject(Model* model, Material* material, std::vector<TransformComponent*> instanceTransforms);
	~InstancedDrawableObject() override;

	void updateObserver() override;

	int getInstanceCount() const override;
protected:
	GLuint getInstanceVbo() override;
private:
	void uploadMatrices();

	std::vector<TransformComponent*> instanceTransforms;
	std::vector<glm::mat4> matrices;
	GLuint instanceVbo = 0;
	bool dirty = true; // matrices need to be re-uploaded
};

#endif