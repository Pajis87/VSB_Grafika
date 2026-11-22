// This file was created by Pavel Brazda - BRA0241

#ifndef TEXTURE_MATERIAL_H
#define TEXTURE_MATERIAL_H

#include "../includer.h"
#include "Material.h"

class TexturedMaterial : public Material {
public:
	TexturedMaterial(ShaderProgram* shaderProgram, const char* texturePath, float uvScale = 1.0f);
	void use() override;
private:
	GLuint textureID = 0;
	float uvScale;
};

#endif