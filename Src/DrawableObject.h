// This file was created by Pavel Brazda - BRA0241

#ifndef GAME_OBJECT_H
#define GAME_OBJECT_H

#include "gl_includer.h"
#include "Model.h"
#include "Material.h"
#include "SceneObject.h"

class DrawableObject : public SceneObject {
public:
	DrawableObject(Model* model, Material* material);
	DrawableObject(Model* model, Material* material, int id);

	void setMaterial(Material* material);
	void setCamera(Camera* camera);

	void draw();
	virtual void start();
	virtual void update();

	int getID();

protected:
	Material* material;
	Model* model;

	int id = -1;
};

#endif