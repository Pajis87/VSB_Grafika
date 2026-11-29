// This file was created by Pavel Brazda - BRA0241

#include "ShaderProgram.h"


ShaderProgram::ShaderProgram(const char* vertexShaderFile, const char* fragmentShaderFile) {
	this->vertexShader = createShaderFromFile(GL_VERTEX_SHADER, vertexShaderFile);
	this->fragmentShader = createShaderFromFile(GL_FRAGMENT_SHADER, fragmentShaderFile);

	this->shaderProgram = glCreateProgram();
	glAttachShader(this->shaderProgram, this->fragmentShader);
	glAttachShader(this->shaderProgram, this->vertexShader);
	glLinkProgram(this->shaderProgram);
}



void ShaderProgram::setVariable(const GLchar* name, glm::mat4 matrix) const {
	glUseProgram(this->shaderProgram);
	int location = glGetUniformLocation(this->shaderProgram, name);
	if (location != -1) {
		glUniformMatrix4fv(location, 1, GL_FALSE, &matrix[0][0]);
	}
	glUseProgram(0);
}

void ShaderProgram::setVariable(const GLchar* name, const glm::vec3 vector) const {
	glUseProgram(this->shaderProgram);
	int location = glGetUniformLocation(this->shaderProgram, name);
	if (location != -1) {
		glUniform3f(location, vector.x, vector.y, vector.z);
	}
	glUseProgram(0);
}


void ShaderProgram::setVariable(const GLchar* name, const int num) const {
	glUseProgram(this->shaderProgram);
	int location = glGetUniformLocation(this->shaderProgram, name);
	if (location != -1) {
		glUniform1i(location, num);
	}
	glUseProgram(0);
}

void ShaderProgram::setVariable(const GLchar* name, const float num) const {
	glUseProgram(this->shaderProgram);
	int location = glGetUniformLocation(this->shaderProgram, name);
	if (location != -1) {
		glUniform1f(location, num);
	}
	glUseProgram(0);
}


bool ShaderProgram::bindUniformBlock(const GLchar* name, const GLuint bindingPoint) const {
	const GLuint blockIndex = glGetUniformBlockIndex(this->shaderProgram, name);
	if (blockIndex == GL_INVALID_INDEX) {
		return false;
	}
	glUniformBlockBinding(this->shaderProgram, blockIndex, bindingPoint);
	return true;
}

void ShaderProgram::useShaderProgram() const {
	glUseProgram(this->shaderProgram);
}

void ShaderProgram::setCamera(Camera* camera) {
	this->camera = camera;
	camera->attach(this);
	updateObserver();
}

void ShaderProgram::updateObserver() {
	setVariable("viewMatrix", camera->getViewMatrix());
	setVariable("projectionMatrix", camera->getProjectionMatrix());
	setVariable("cameraPosition", camera->getPosition());
}



GLuint ShaderProgram::createShaderFromFile(GLenum shaderType, const char* shaderFile) {
	// Creates an empty shader
	GLuint shaderID = glCreateShader(shaderType);

	if (shaderID == 0) {
		std::cout << "Unable to create shader" << std::endl;
		exit(EXIT_FAILURE);
	}

	//Loading the contents of a file into a variable
	std::ifstream file(shaderFile);
	if (!file.is_open()) {
		std::cout << "Unable to open file " << shaderFile << std::endl;
		glDeleteShader(shaderID);
		exit(-1);
	}
	std::string shaderCode((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());

	// Set the shader source code
	const char* source = shaderCode.c_str();
	glShaderSource(shaderID, 1, &source, nullptr);

	// Compile the shader source code
	glCompileShader(shaderID);

	// Check specialization/compilation status
	GLint success;
	glGetShaderiv(shaderID, GL_COMPILE_STATUS, &success);
	if (!success) {
		char infoLog[1024];
		glGetShaderInfoLog(shaderID, sizeof(infoLog), nullptr, infoLog);
		std::cout
			<< "Shader failed:\n"
			<< infoLog << std::endl;
		glDeleteShader(shaderID);
		exit(1);
	}
	return shaderID;
}
