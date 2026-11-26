// This file was created by Pavel Brazda - BRA0241

#ifndef SHADER_PROGRAM_H
#define SHADER_PROGRAM_H

#include "includer.h"
#include "../Helpers/Observer.h"
#include "Camera.h"

class ShaderProgram : public Observer {
public:
	ShaderProgram(const char* vertexShaderFile, const char* fragmentShaderFile);
	void setVariable(const GLchar* name, glm::mat4 matrix);
	void setVariable(const GLchar* name, glm::vec3 vector);
	void setVariable(const GLchar* name, int num);
	void setVariable(const GLchar* name, float num);
	void useShaderProgram();
	void setCamera(Camera* camera);

	void updateObserver() override;
	GLuint shaderProgram; // TODO: move back to private
private:
	Camera* camera;
	GLuint vertexShader;
	GLuint fragmentShader;
	GLuint createShaderFromFile(GLenum shaderType, const char* shaderFile);
};

#endif