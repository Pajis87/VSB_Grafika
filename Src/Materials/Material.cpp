// This file was created by Pavel Brazda - BRA0241


#include "../Materials/Material.h"


Material::Material(ShaderProgram* shaderProgram) {
	this->shaderProgram = shaderProgram;
}
void Material::use() {
	this->shaderProgram->setVariable("shininess", this->shininess);
	this->shaderProgram->setVariable("ambient", this->ambient);
	this->shaderProgram->useShaderProgram();
}
ShaderProgram* Material::getShaderProgram() {
	return shaderProgram;
}