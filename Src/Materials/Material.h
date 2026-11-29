// This file was created by Pavel Brazda - BRA0241

#ifndef MATERIAL_H
#define MATERIAL_H

#include "../includer.h"
#include "../ShaderProgram.h"

class Material {
public:
	Material(ShaderProgram* shaderProgram);
	virtual void use();
	ShaderProgram* getShaderProgram();
	float shininess = 32.0f;
	float ambient = 0.03f;

protected:
	ShaderProgram* shaderProgram;
};

#endif