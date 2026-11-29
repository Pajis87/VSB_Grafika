// This file was created by Pavel Brazda - BRA0241

#ifndef GAME_OBJECT_H
#define GAME_OBJECT_H

#include "includer.h"
#include "Model.h"
#include "Materials/Material.h"
#include "SceneObject.h"

class DrawableObject : public SceneObject {
public:
	DrawableObject(Model* model, Material* material);
	DrawableObject(Model* model, Material* material, int id);

	void setMaterial(Material* material); // TODO: I can just use the public attribute, no need for this method
	void setCamera(Camera* camera);

	// Always drawn instanced, a plain object is one instance with an identity instance matrix
	// and its transform passed as modelMatrix
	virtual void draw();
	virtual int getInstanceCount() const;
	int getID();
	Material* material;
protected:
	// Buffer with one glm::mat4 per instance, read by the vertex shader at locations 3-6
	virtual GLuint getInstanceVbo();
	// Shared buffer holding a single identity matrix, used by all non-instanced objects
	static GLuint getIdentityInstanceVbo();

	Model* model;

	int id = -1;
};

#endif