// This file was created by Pavel Brazda - BRA0241

#ifndef SHADER_PROGRAM_MANAGER_H
#define SHADER_PROGRAM_MANAGER_H

#include "../gl_includer.h"
#include "../ShaderProgram.h"

class ShaderProgramManager {
public:
	ShaderProgram* getShaderProgram(const std::string& name);
	ShaderProgram* addShaderProgram(const std::string& name, std::unique_ptr<ShaderProgram> shaderProgram);

	void setupShaderPrograms();
private:
	std::map<std::string, std::unique_ptr<ShaderProgram>> shaderPrograms;
};

#endif