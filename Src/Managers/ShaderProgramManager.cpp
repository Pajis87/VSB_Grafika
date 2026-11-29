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
	// All vertex shaders (except skybox) read a per-instance matrix at locations 3-6,
	// so every program works for both instanced and non-instanced objects.
	addShaderProgram("basic", std::make_unique<ShaderProgram>("Assets/shaders/pos_color.vert", "Assets/shaders/vertex_color.frag"));
	// Uses only the position, so it works with any vertex layout
	addShaderProgram("solid_color", std::make_unique<ShaderProgram>("Assets/shaders/pos_color.vert", "Assets/shaders/solid_color.frag"));
	addShaderProgram("skybox", std::make_unique<ShaderProgram>("Assets/shaders/skybox.vert", "Assets/shaders/skybox.frag"));
	// Untextured models: layout pos(0), color(1), normal(2)
	addShaderProgram("phong", std::make_unique<ShaderProgram>("Assets/shaders/pos_color_normal.vert", "Assets/shaders/blinn_phong_vertex_color.frag"));
	// Textured models: layout pos(0), normal(1), uv(2)
	addShaderProgram("textured_phong", std::make_unique<ShaderProgram>("Assets/shaders/pos_normal_uv.vert", "Assets/shaders/blinn_phong_texture.frag"));

	addShaderProgram("clock", std::make_unique<ShaderProgram>("Assets/shaders/clock.vert", "Assets/shaders/vertex_color.frag"));
	addShaderProgram("tree1", std::make_unique<ShaderProgram>("Assets/shaders/tree.vert", "Assets/shaders/vertex_color.frag"));
	addShaderProgram("tree2", std::make_unique<ShaderProgram>("Assets/shaders/tree2.vert", "Assets/shaders/vertex_color.frag"));
	addShaderProgram("bush", std::make_unique<ShaderProgram>("Assets/shaders/bush.vert", "Assets/shaders/vertex_color.frag"));

}