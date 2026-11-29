// This file was created by Pavel Brazda - BRA0241

#include "SkyBoxMaterial.h"

SkyBoxMaterial::SkyBoxMaterial(ShaderProgram* shaderProgram, Texture* cubemapTexture)
    : Material(shaderProgram, cubemapTexture) {}

void SkyBoxMaterial::use() {
    // setVariable() unbinds the program (glUseProgram(0)), so it must come before useShaderProgram()
    this->shaderProgram->setVariable("skybox", 0);
    this->shaderProgram->useShaderProgram();
    this->texture->bind(0);
}