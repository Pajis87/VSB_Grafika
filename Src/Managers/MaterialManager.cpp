// This file was created by Pavel Brazda - BRA0241

#include "MaterialManager.h"
#include "../Materials/TexturedMaterial.h"
#include "../Materials/SkyBoxMaterial.h"

MaterialManager::MaterialManager(ShaderProgramManager* shaderProgramManager) {
	this->shaderProgramManager = shaderProgramManager;
}

Material* MaterialManager::getMaterial(const std::string& name) {
	auto it = materials.find(name);
	if (it != materials.end()) {
		return it->second.get();
	}
	throw std::invalid_argument("Trying to reference Material that does not exist. Called getMaterial with invalid name.");
}

Material* MaterialManager::addMaterial(const std::string& name, std::unique_ptr<Material> material) {
	this->materials[name] = std::move(material);
	return this->materials[name].get();
}


void MaterialManager::setupMaterials() {
	addMaterial("basic", std::make_unique<Material>(this->shaderProgramManager->getShaderProgram("basic")));
	addMaterial("textured", std::make_unique<TexturedMaterial>(this->shaderProgramManager->getShaderProgram("textured"), "Assets/textures/wooden_floor.jpg"));
	addMaterial("shrek", std::make_unique<TexturedMaterial>(this->shaderProgramManager->getShaderProgram("textured"), "Assets/textures/shrek.png"));
	addMaterial("eb408", std::make_unique<TexturedMaterial>(this->shaderProgramManager->getShaderProgram("textured"), "Assets/textures/eb408.png"));
	addMaterial("whiteboard", std::make_unique<TexturedMaterial>(this->shaderProgramManager->getShaderProgram("textured"), "Assets/textures/whiteboard.png"));
	addMaterial("table", std::make_unique<TexturedMaterial>(this->shaderProgramManager->getShaderProgram("textured"), "Assets/textures/table.png"));
	addMaterial("chair", std::make_unique<TexturedMaterial>(this->shaderProgramManager->getShaderProgram("textured"), "Assets/textures/chair.png"));
	addMaterial("ground", std::make_unique<TexturedMaterial>(this->shaderProgramManager->getShaderProgram("textured_phong"), "Assets/textures/ground.jpg", 30.0f));

	std::vector<std::string> faces = {
		"Assets/textures/skybox/posx.jpg",
		"Assets/textures/skybox/negx.jpg",
		"Assets/textures/skybox/posy.jpg",
		"Assets/textures/skybox/negy.jpg",
		"Assets/textures/skybox/posz.jpg",
		"Assets/textures/skybox/negz.jpg"
	};
	addMaterial("skybox", std::make_unique<SkyBoxMaterial>(this->shaderProgramManager->getShaderProgram("skybox"), faces));
	addMaterial("selected", std::make_unique<Material>(this->shaderProgramManager->getShaderProgram("selected")));
	addMaterial("phong", std::make_unique<Material>(this->shaderProgramManager->getShaderProgram("phong")));
}