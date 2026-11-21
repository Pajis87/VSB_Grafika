// This file was created by Pavel Brazda - BRA0241

#ifndef GAME_OBJECT_H
#define GAME_OBJECT_H

#include "gl_includer.h"
#include "Model.h"
#include "Material.h"
#include "Transform.h"

class DrawableObject {
public:
	virtual ~DrawableObject() = default;

	DrawableObject(Model* model, Material* material);
	DrawableObject(Model* model, Material* material, int id);
	Transform& getTransform();

	void setMaterial(Material* material);
	void setCamera(Camera* camera);

	void draw();
	virtual void start();
	virtual void update();

	int getID();

protected:
	Transform transform;
	Material* material;
	Model* model;

	int id = -1;
};

#endif