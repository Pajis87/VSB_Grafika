// This file was created by Pavel Brazda - BRA0241

#ifndef MATERIAL_MANAGER_H
#define MATERIAL_MANAGER_H

#include "../includer.h"
#include "../Materials/Material.h"
#include "ShaderProgramManager.h"
#include "TextureManager.h"

class MaterialManager {
public:
	MaterialManager() = default;
	MaterialManager(ShaderProgramManager* shaderProgramManager, TextureManager* textureManager);
	Material* getMaterial(const std::string& name);
	Material* addMaterial(const std::string& name, std::unique_ptr<Material> material);

	void setupMaterials();
private:
	std::map<std::string, std::unique_ptr<Material>> materials;
	ShaderProgramManager* shaderProgramManager;
	TextureManager* textureManager;
};

#endif