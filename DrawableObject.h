// This file was created by Pavel Brazda - BRA0241

#ifndef GAME_OBJECT_H
#define GAME_OBJECT_H

#include "gl_includer.h"
#include "Model.h"
#include "Material.h"
#include "Transform.h"

class DrawableObject {
public:
	DrawableObject(Model* model, Material* material);
	Transform& getTransform();

	void setShaderProgram(Material* material);
	void setCamera(Camera* camera);

	void draw();
	virtual void start();
	virtual void update();


protected:
	Transform transform;
	Material* material;
	Model* model;
};

#endif