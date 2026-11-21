// This file was created by Pavel Brazda - BRA0241

#include "TexturedMaterial.h"

TexturedMaterial::TexturedMaterial(ShaderProgram* shaderProgram, const char* texturePath, const float uvScale) : Material(shaderProgram) {
	this->uvScale = uvScale;

	int text_width, text_height, channels;
	stbi_set_flip_vertically_on_load(true);
	unsigned char* data = stbi_load(texturePath, &text_width, &text_height, &channels, 4);
	if (!data) {
		throw std::invalid_argument("Error loading texture: " + std::string(texturePath));
	}
	glActiveTexture(GL_TEXTURE0);
	glGenTextures(1, &textureID);
	glBindTexture(GL_TEXTURE_2D, textureID);

	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, text_width, text_height, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);
	glGenerateMipmap(GL_TEXTURE_2D);

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

	stbi_image_free(data);
	this->shaderProgram->setVariable("textureUnitID", 0);
}

void TexturedMaterial::use() {
	this->shaderProgram->setVariable("uvScale", this->uvScale);
	this->shaderProgram->useShaderProgram();

	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D, textureID);
}
