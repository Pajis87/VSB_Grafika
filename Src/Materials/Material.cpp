// This file was created by Pavel Brazda - BRA0241


#include "../Materials/Material.h"


Material::Material(ShaderProgram* shaderProgram) {
	this->shaderProgram = shaderProgram;
}
void Material::use() {
	this->shaderProgram->useShaderProgram();
}
ShaderProgram* Material::getShaderProgram() {
	return shaderProgram;
}