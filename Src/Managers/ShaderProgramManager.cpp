// This file was created by Pavel Brazda - BRA0241

#include "ShaderProgramManager.h"


ShaderProgram* ShaderProgramManager::getShaderProgram(const std::string& name) {
	auto it = this->shaderPrograms.find(name);
	if (it != this->shaderPrograms.end()) {
		return it->second.get();
	}
	throw std::invalid_argument("Trying to reference ShaderProgram that does not exist. Called getShaderProgram with invalid name.");
}

ShaderProgram* ShaderProgramManager::addShaderProgram(const std::string& name, std::unique_ptr<ShaderProgram> object) {
	this->shaderPrograms[name] = std::move(object);
	return this->shaderPrograms[name].get();
}


void ShaderProgramManager::setupShaderPrograms() {
	/*addShaderProgram("basic", std::make_unique<ShaderProgram>("Assets/shaders/basic.vert", "Assets/shaders/basic.frag"));
	addShaderProgram("textured", std::make_unique<ShaderProgram>("Assets/shaders/textured.vert", "Assets/shaders/textured.frag"));
	addShaderProgram("skybox", std::make_unique<ShaderProgram>("Assets/shaders/skybox.vert", "Assets/shaders/skybox.frag"));
	addShaderProgram("selected", std::make_unique<ShaderProgram>("Assets/shaders/basic.vert", "Assets/shaders/green.frag"));
	addShaderProgram("phong", std::make_unique<ShaderProgram>("Assets/shaders/phong.vert", "Assets/shaders/phong.frag"));
	addShaderProgram("textured_phong", std::make_unique<ShaderProgram>("Assets/shaders/textured_phong.vert", "Assets/shaders/textured_phong.frag"));
	addShaderProgram("phong_instanced", std::make_unique<ShaderProgram>("Assets/shaders/phong_instanced.vert", "Assets/shaders/phong.frag"));
	addShaderProgram("textured_phong_instanced", std::make_unique<ShaderProgram>("Assets/shaders/textured_phong_instanced.vert", "Assets/shaders/textured_phong.frag"));*/
	addShaderProgram("basic", std::make_unique<ShaderProgram>("Assets/shaders/basic.vert", "Assets/shaders/basic.frag"));
	addShaderProgram("selected", std::make_unique<ShaderProgram>("Assets/shaders/basic.vert", "Assets/shaders/green.frag"));
	addShaderProgram("skybox", std::make_unique<ShaderProgram>("Assets/shaders/skybox.vert", "Assets/shaders/skybox.frag"));
	// Untextured models: layout pos(0), color(1), normal(2)
	addShaderProgram("phong", std::make_unique<ShaderProgram>("Assets/shaders/phong.vert", "Assets/shaders/phong.frag"));
	addShaderProgram("phong_instanced", std::make_unique<ShaderProgram>("Assets/shaders/phong_instanced.vert", "Assets/shaders/phong.frag"));
	// Textured models: layout pos(0), normal(1), uv(2)
	addShaderProgram("textured_phong", std::make_unique<ShaderProgram>("Assets/shaders/textured_phong.vert", "Assets/shaders/textured_phong.frag"));
	addShaderProgram("textured_phong_instanced", std::make_unique<ShaderProgram>("Assets/shaders/textured_phong_instanced.vert", "Assets/shaders/textured_phong.frag"));
}