// This file was created by Pavel Brazda - BRA0241

#ifndef SKY_BOX_MATERIAL_H
#define SKY_BOX_MATERIAL_H

#include "Material.h"

class SkyBoxMaterial : public Material {
public:
    SkyBoxMaterial(ShaderProgram* shaderProgram, Texture* cubemapTexture);
    void use() override;
};

#endif