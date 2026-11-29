// This file was created by Pavel Brazda - BRA0241

#include "MaterialManager.h"
#include "../Materials/SkyBoxMaterial.h"

MaterialManager::MaterialManager(ShaderProgramManager* shaderProgramManager, TextureManager* textureManager) {
	this->shaderProgramManager = shaderProgramManager;
	this->textureManager = textureManager;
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
	/*addMaterial("basic", std::make_unique<Material>(this->shaderProgramManager->getShaderProgram("basic")));
	addMaterial("textured", std::make_unique<TexturedMaterial>(this->shaderProgramManager->getShaderProgram("textured"), "Assets/textures/wooden_floor.jpg"));
	addMaterial("shrek", std::make_unique<TexturedMaterial>(this->shaderProgramManager->getShaderProgram("textured_phong"), "Assets/textures/shrek.png"));
	addMaterial("eb408", std::make_unique<TexturedMaterial>(this->shaderProgramManager->getShaderProgram("textured"), "Assets/textures/eb408.png"));
	addMaterial("whiteboard", std::make_unique<TexturedMaterial>(this->shaderProgramManager->getShaderProgram("textured"), "Assets/textures/whiteboard.png"));
	addMaterial("table", std::make_unique<TexturedMaterial>(this->shaderProgramManager->getShaderProgram("textured"), "Assets/textures/table.png"));
	addMaterial("chair", std::make_unique<TexturedMaterial>(this->shaderProgramManager->getShaderProgram("textured"), "Assets/textures/chair.png"));
	addMaterial("ground", std::make_unique<TexturedMaterial>(this->shaderProgramManager->getShaderProgram("textured_phong"), "Assets/textures/ground.jpg", 30.0f));
	addMaterial("tree3", std::make_unique<TexturedMaterial>(this->shaderProgramManager->getShaderProgram("textured_phong"), "Assets/textures/tree3.png"));
	addMaterial("tree3_instanced", std::make_unique<TexturedMaterial>(this->shaderProgramManager->getShaderProgram("textured_phong_instanced"), "Assets/textures/tree3.png"));

	std::vector<std::string> skybox_faces = {
		"Assets/textures/skybox/posx.jpg",
		"Assets/textures/skybox/negx.jpg",
		"Assets/textures/skybox/posy.jpg",
		"Assets/textures/skybox/negy.jpg",
		"Assets/textures/skybox/posz.jpg",
		"Assets/textures/skybox/negz.jpg"
	};
	std::vector<std::string> skybox_dark_faces = {
		"Assets/textures/skybox_dark/skybox-rift-444-px.png",
		"Assets/textures/skybox_dark/skybox-rift-444-nx.png",
		"Assets/textures/skybox_dark/skybox-rift-444-py.png",
		"Assets/textures/skybox_dark/skybox-rift-444-ny.png",
		"Assets/textures/skybox_dark/skybox-rift-444-pz.png",
		"Assets/textures/skybox_dark/skybox-rift-444-nz.png"
	};
	addMaterial("skybox", std::make_unique<SkyBoxMaterial>(this->shaderProgramManager->getShaderProgram("skybox"), skybox_faces));
	addMaterial("skybox_dark", std::make_unique<SkyBoxMaterial>(this->shaderProgramManager->getShaderProgram("skybox"), skybox_dark_faces));
	addMaterial("selected", std::make_unique<Material>(this->shaderProgramManager->getShaderProgram("selected")));
	addMaterial("phong", std::make_unique<Material>(this->shaderProgramManager->getShaderProgram("phong")));
	addMaterial("phong_instanced", std::make_unique<Material>(this->shaderProgramManager->getShaderProgram("phong_instanced")));*/

	auto* basicShader         = shaderProgramManager->getShaderProgram("basic");
	auto* solidColorShader    = shaderProgramManager->getShaderProgram("solid_color");
	auto* phongShader        = shaderProgramManager->getShaderProgram("phong");
	auto* texturedPhongShader = shaderProgramManager->getShaderProgram("textured_phong");
	auto* skyboxShader        = shaderProgramManager->getShaderProgram("skybox");

	// Every material works for both DrawableObject and InstancedDrawableObject

	// Untextured materials - for models with layout pos/color/normal
	addMaterial("basic", std::make_unique<Material>(basicShader));
	addMaterial("phong", std::make_unique<Material>(phongShader));

	addMaterial("planet", std::make_unique<Material>(phongShader))->ambient = 0.2;
	addMaterial("clock", std::make_unique<Material>(shaderProgramManager->getShaderProgram("clock")));
	addMaterial("tree1", std::make_unique<Material>(shaderProgramManager->getShaderProgram("tree1")));
	addMaterial("tree2", std::make_unique<Material>(shaderProgramManager->getShaderProgram("tree2")));
	addMaterial("bush", std::make_unique<Material>(shaderProgramManager->getShaderProgram("bush")));
	Material* porsheMaterial = addMaterial("porshe", std::make_unique<Material>(phongShader));
	porsheMaterial->shininess = 64.0f;
	porsheMaterial->ambient = 0.2f;

	addMaterial("porsheWheel", std::make_unique<Material>(texturedPhongShader, textureManager->getTexture("Assets/textures/janttto.png")));

	// Unlit green highlight of a selected object, works with any vertex layout
	addMaterial("selected", std::make_unique<Material>(solidColorShader, glm::vec3(0.0f, 1.0f, 0.0f)));

	// Textured lit materials - for models with layout pos/normal/uv (cached via TextureManager)
	addMaterial("textured", std::make_unique<Material>(texturedPhongShader, textureManager->getTexture("Assets/textures/wooden_floor.jpg")));
	addMaterial("shrek", std::make_unique<Material>(texturedPhongShader, textureManager->getTexture("Assets/textures/shrek.png")));
	addMaterial("eb408", std::make_unique<Material>(texturedPhongShader, textureManager->getTexture("Assets/textures/eb408.png")))->shininess = 1.0f;
	addMaterial("whiteboard", std::make_unique<Material>(texturedPhongShader, textureManager->getTexture("Assets/textures/whiteboard.png")));
	addMaterial("table", std::make_unique<Material>(texturedPhongShader, textureManager->getTexture("Assets/textures/table.png")));
	addMaterial("chair", std::make_unique<Material>(texturedPhongShader, textureManager->getTexture("Assets/textures/chair.png")));
	addMaterial("ground", std::make_unique<Material>(texturedPhongShader, textureManager->getTexture("Assets/textures/ground.jpg"), 30.0f));
	addMaterial("tree3", std::make_unique<Material>(texturedPhongShader, textureManager->getTexture("Assets/textures/tree3.png")));


	addMaterial("skybox", std::make_unique<SkyBoxMaterial>(
		skyboxShader,
		textureManager->getCubemap({
			"Assets/textures/skybox/posx.jpg",
			"Assets/textures/skybox/negx.jpg",
			"Assets/textures/skybox/posy.jpg",
			"Assets/textures/skybox/negy.jpg",
			"Assets/textures/skybox/posz.jpg",
			"Assets/textures/skybox/negz.jpg"
		})
	));

	addMaterial("skybox_dark", std::make_unique<SkyBoxMaterial>(
		skyboxShader,
		textureManager->getCubemap({
			"Assets/textures/skybox_dark/skybox-rift-444-px.png",
			"Assets/textures/skybox_dark/skybox-rift-444-nx.png",
			"Assets/textures/skybox_dark/skybox-rift-444-py.png",
			"Assets/textures/skybox_dark/skybox-rift-444-ny.png",
			"Assets/textures/skybox_dark/skybox-rift-444-pz.png",
			"Assets/textures/skybox_dark/skybox-rift-444-nz.png"
		})
	));
}