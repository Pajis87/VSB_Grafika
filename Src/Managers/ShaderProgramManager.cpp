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
	addShaderProgram("basic", std::make_unique<ShaderProgram>("Assets/shaders/pos_color.vert", "Assets/shaders/vertex_color.frag"));
	addShaderProgram("solid_color", std::make_unique<ShaderProgram>("Assets/shaders/pos_color.vert", "Assets/shaders/solid_color.frag"));
	addShaderProgram("skybox", std::make_unique<ShaderProgram>("Assets/shaders/skybox.vert", "Assets/shaders/skybox.frag"));
	addShaderProgram("phong", std::make_unique<ShaderProgram>("Assets/shaders/pos_color_normal.vert", "Assets/shaders/blinn_phong_vertex_color.frag"));
	addShaderProgram("textured_phong", std::make_unique<ShaderProgram>("Assets/shaders/pos_normal_uv.vert", "Assets/shaders/blinn_phong_texture.frag"));

	addShaderProgram("clock", std::make_unique<ShaderProgram>("Assets/shaders/clock.vert", "Assets/shaders/vertex_color.frag"));
	addShaderProgram("tree1", std::make_unique<ShaderProgram>("Assets/shaders/tree.vert", "Assets/shaders/vertex_color.frag"));
	addShaderProgram("tree2", std::make_unique<ShaderProgram>("Assets/shaders/tree2.vert", "Assets/shaders/vertex_color.frag"));
	addShaderProgram("bush", std::make_unique<ShaderProgram>("Assets/shaders/bush.vert", "Assets/shaders/vertex_color.frag"));

}