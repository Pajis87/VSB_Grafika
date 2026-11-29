// This file was created by Pavel Brazda - BRA0241

#include "ModelManager.h"
#include "../../Assets/models/sphere.h"
#include "../../Assets/models/tree.h"
#include "../../Assets/models/tree2.h"
#include "../../Assets/models/tree3.h"
#include "../../Assets/models/bush.h"
#include "../../Assets/models/grass.h"
#include "../../Assets/models/sun.h"
#include "../../Assets/models/earth.h"
#include "../../Assets/models/moon.h"
#include "../../Assets/models/superman.h"
#include "../../Assets/models/login.h"
#include "../../Assets/models/clock.h"
#include "../../Assets/models/shrek.h"
#include "../../Assets/models/eb408.h"
#include "../../Assets/models/whiteboard.h"
#include "../../Assets/models/table.h"
#include "../../Assets/models/chair.h"
#include "../../Assets/models/skybox.h"
#include "../../Assets/models/light.h"
#include "../../Assets/models/stage.h"
#include "../../Assets/models/porshe911.h"
#include "../../Assets/models/porsheLights.h"
#include "../../Assets/models/porsheBackLights.h"
#include "../../Assets/models/porsheWheel.h"


Model* ModelManager::getModel(const std::string& name) {
	auto it = models.find(name);
	if (it != models.end()) {
		return it->second.get();
	}
	throw std::invalid_argument("Trying to reference Model that does not exist. Called getModel with invalid name.");
}

Model* ModelManager::addModel(const std::string& name, std::unique_ptr<Model> model) {
	this->models[name] = std::move(model);
	return this->models[name].get();
}


void ModelManager::setupModels() {
	std::vector<int> one = { 3 };
	std::vector<int> two = { 3, 3 };
	std::vector<int> three = { 3, 3, 3 };
	std::vector<int> tex = { 3, 3, 2 };

	const float triangle_points[] = {
		0.0f, 0.5f, 0.0f, 1.0f, 0.0f, 0.0f,
		0.5f, -0.5f, 0.0f, 0.0f, 1.0f, 0.0f,
		-0.5f, -0.5f, 0.0f, 0.0f, 0.0f, 1.0f
	};

	const float forest_ground_points[] = {
		-1.0f, 0.0f, -1.0f, 0.0, 1.0, 0.0,
		1.0f, 0.0f, -1.0f, 0.0, 1.0, 0.0,
		1.0f, 0.0f, 1.0f, 0.0, 1.0, 0.0,
		1.0f, 0.0f, 1.0f, 0.0, 1.0, 0.0,
		-1.0f, 0.0f, 1.0f, 0.0, 1.0, 0.0,
		-1.0f, 0.0f, -1.0f, 0.0, 1.0, 0.0
	};

	const float textured_plane_points[] = {
		1.0f, 0.0f, 1.0f,   0.0f, 1.0f, 0.0f,   0.0f, 0.0f,
		1.0f, 0.0f,-1.0f,   0.0f, 1.0f, 0.0f,   1.0f, 0.0f,
	   -1.0f, 0.0f,-1.0f,   0.0f, 1.0f, 0.0f,   1.0f, 1.0f,

	   -1.0f, 0.0f, 1.0f,   0.0f, 1.0f, 0.0f,   0.0f, 1.0f,
		1.0f, 0.0f, 1.0f,   0.0f, 1.0f, 0.0f,   0.0f, 0.0f,
	   -1.0f, 0.0f,-1.0f,   0.0f, 1.0f, 0.0f,   1.0f, 1.0f
	};


	addModel("triangle", std::make_unique<Model>(triangle_points, two));
	addModel("sphere", std::make_unique<Model>(sphere, three));
	addModel("tree", std::make_unique<Model>(tree, two));
	addModel("tree2", std::make_unique<Model>(tree2, two));
	addModel("tree3", std::make_unique<Model>(tree3, tex));
	addModel("bush", std::make_unique<Model>(bush, two));
	addModel("grass", std::make_unique<Model>(grass, two));
	addModel("sun", std::make_unique<Model>(sun, three));
	addModel("earth", std::make_unique<Model>(earth, three));
	addModel("moon", std::make_unique<Model>(moon, three));
	addModel("superman", std::make_unique<Model>(superman, three));
	addModel("login", std::make_unique<Model>(login_points, three));
	addModel("clock", std::make_unique<Model>(clockModel, three));
	addModel("old_ground", std::make_unique<Model>(forest_ground_points, two));
	addModel("ground", std::make_unique<Model>(textured_plane_points, tex));
	addModel("textured_plane", std::make_unique<Model>(textured_plane_points, tex));
	addModel("shrek", std::make_unique<Model>(shrek, tex));
	addModel("eb408", std::make_unique<Model>(eb408, tex));
	addModel("whiteboard", std::make_unique<Model>(whiteboard, tex));
	addModel("table", std::make_unique<Model>(table, tex));
	addModel("chair", std::make_unique<Model>(chair, tex));
	addModel("skybox", std::make_unique<Model>(skybox, one));
	addModel("sphere", std::make_unique<Model>(sphere, three));
	addModel("light", std::make_unique<Model>(light, three));
	addModel("stage", std::make_unique<Model>(stage, three));
	addModel("porshe911", std::make_unique<Model>(porshe911, three));
	addModel("porsheLights", std::make_unique<Model>(porsheLights, three));
	addModel("porsheBackLights", std::make_unique<Model>(porsheBackLights, three));
	addModel("porsheWheel", std::make_unique<Model>(porsheWheel, three));
}