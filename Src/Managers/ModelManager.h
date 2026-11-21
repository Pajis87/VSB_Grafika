// This file was created by Pavel Brazda - BRA0241

#ifndef MODEL_MANAGER_H
#define MODEL_MANAGER_H

#include "../gl_includer.h"
#include "../Model.h"

class ModelManager {
public:
	Model* getModel(const std::string& name);
	Model* addModel(const std::string& name, std::unique_ptr<Model> model);

	void setupModels();
private:
	std::map<std::string, std::unique_ptr<Model>> models;
};

#endif