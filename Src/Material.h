// This file was created by Pavel Brazda - BRA0241

#ifndef MATERIAL_H
#define MATERIAL_H

#include "../gl_includer.h"
#include "../ShaderProgram.h"

class Material {
public:
	Material(ShaderProgram* shaderProgram);
	virtual void use();
	ShaderProgram* getShaderProgram();
protected:
	ShaderProgram* shaderProgram;
};

#endif