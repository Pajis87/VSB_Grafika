// This file was created by Pavel Brazda - BRA0241

#include "../Materials/Material.h"

Material::Material(ShaderProgram* shaderProgram, Texture* texture, const float uvScale) {
	this->shaderProgram = shaderProgram;
	this->uvScale = uvScale;
	if (texture == nullptr)
		this->texture = getDefaultTexture();
	else
		this->texture = texture;
}

Material::Material(ShaderProgram* shaderProgram, const glm::vec3& diffuseColor, const float shininess) {
	this->shaderProgram = shaderProgram;
	this->diffuseColor = diffuseColor;
	this->shininess = shininess;
	this->texture = getDefaultTexture();
}

void Material::use() {
	this->shaderProgram->setVariable("diffuseColor", this->diffuseColor);
	this->shaderProgram->setVariable("shininess", this->shininess);
	this->shaderProgram->setVariable("ambient", this->ambient);
	this->shaderProgram->setVariable("uvScale", this->uvScale);
	this->shaderProgram->setVariable("textureUnitID", 0);

	this->shaderProgram->useShaderProgram();

	this->texture->bind(0);
}

Texture* Material::getDefaultTexture() {
	static const unsigned char whitePixel[4] = { 255, 255, 255, 255 };
	static Texture defaultWhite(whitePixel, 1, 1);
	return &defaultWhite;
}


ShaderProgram* Material::getShaderProgram() const {
	return shaderProgram;
}

void Material::setTexture(Texture* texture) {
	this->texture = texture;
}
