// This file was created by Pavel Brazda - BRA0241

#ifndef MATERIAL_H
#define MATERIAL_H

#include "../Texture.h"
#include "../includer.h"
#include "../ShaderProgram.h"

class Material {
public:
	Material(ShaderProgram* shaderProgram, Texture* texture = nullptr, float uvScale = 1.0f);
	Material(ShaderProgram* shaderProgram, const glm::vec3& diffuseColor, float shininess = 32.0f);
	virtual ~Material() = default;

	virtual void use();
	ShaderProgram* getShaderProgram() const;

	void setTexture(Texture* texture);

	glm::vec3 diffuseColor = glm::vec3(1.0f);
	float shininess = 32.0f;
	float ambient = 0.03f;
	float uvScale = 1.0f;

	ShaderProgram* shaderProgram;
protected:
	static Texture* getDefaultTexture();
	Texture* texture = nullptr;
};

#endif