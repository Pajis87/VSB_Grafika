// This file was created by Pavel Brazda - BRA0241

#ifndef SHADER_PROGRAM_H
#define SHADER_PROGRAM_H

#include "includer.h"
#include "../Helpers/Observer.h"
#include "Camera.h"

class ShaderProgram : public Observer {
public:
	ShaderProgram(const char* vertexShaderFile, const char* fragmentShaderFile);
	void setVariable(const GLchar* name, glm::mat4 matrix) const;
	void setVariable(const GLchar* name, glm::vec3 vector) const;
	void setVariable(const GLchar* name, int num) const;
	void setVariable(const GLchar* name, float num) const;
	bool bindUniformBlock(const GLchar* name, GLuint bindingPoint) const;
	void useShaderProgram() const;
	void setCamera(Camera* camera);

	void updateObserver() override;
private:
	Camera* camera;
	GLuint vertexShader;
	GLuint fragmentShader;
	GLuint createShaderFromFile(GLenum shaderType, const char* shaderFile);
	GLuint shaderProgram;
};

#endif