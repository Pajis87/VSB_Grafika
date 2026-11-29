// This file was created by Pavel Brazda - BRA0241

#include "SkyBoxMaterial.h"

SkyBoxMaterial::SkyBoxMaterial(ShaderProgram* shaderProgram, Texture* cubemapTexture)
    : Material(shaderProgram, cubemapTexture) {}

void SkyBoxMaterial::use() {
    this->shaderProgram->setVariable("skybox", 0);
    this->shaderProgram->useShaderProgram();
    this->texture->bind(0);
}