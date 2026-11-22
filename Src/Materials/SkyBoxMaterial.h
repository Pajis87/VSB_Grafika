// This file was created by Pavel Brazda - BRA0241

#ifndef SKY_BOX_MATERIAL_H
#define SKY_BOX_MATERIAL_H

#include "../includer.h"
#include "Material.h"

class SkyBoxMaterial : public Material {
public:
    SkyBoxMaterial(ShaderProgram* shaderProgram, const std::vector<std::string>& faces);
	void use() override;
private:
	GLuint textureID = 0;
};

#endif