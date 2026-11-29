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
	void setCamera(Camera* camera) const;

	virtual void draw();
	virtual int getInstanceCount() const;
	int getID() const;
	Material* material;
protected:
	virtual GLuint getInstanceVbo();
	static GLuint getIdentityInstanceVbo();

	Model* model;
	int id = -1;
};

#endif