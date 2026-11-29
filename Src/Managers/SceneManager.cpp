// This file was created by Pavel Brazda - BRA0241

#include "SceneManager.h"

SceneManager::SceneManager(ObjectManager* objectManager) {
	this->objectManager = objectManager;
	this->activeScene = nullptr;
}

void SceneManager::setActiveScene(const std::string& name) {
	this->activeScene = getScene(name);
	this->activeScene->setupLights();
	this->activeScene->updateLights(true);

	std::cout << name << " set as an active scene" << std::endl;
}

Scene* SceneManager::getActiveScene() {
	return this->activeScene;
}

Scene* SceneManager::getScene(const std::string& name) {
	auto it = scenes.find(name);
	if (it != scenes.end()) {
		return it->second.get();
	}
	throw std::invalid_argument("Trying to reference Scene that does not exist. Called getScene with invalid name.");
}

Scene* SceneManager::addScene(const std::string& name, std::unique_ptr<Scene> scene) {
	this->scenes[name] = std::move(scene);
	return this->scenes[name].get();
}


void SceneManager::setupScenes() {

	//
	// TRIANGLE SCENES - NORMAL AND SWITCHED
	//

	Scene* triangle = addScene("triangle", std::make_unique<Scene>());
	triangle->addObject(objectManager->getObject("triangle"));
	triangle->setActiveCamera(objectManager->getCamera("main"));

	Scene* triangle_switched = addScene("triangle_switched", std::make_unique<Scene>());
	triangle_switched->addObject(objectManager->getObject("triangle_switched"));
	triangle_switched->setActiveCamera(objectManager->getCamera("main"));



	//
	// SOLAR SYSTEM SCENE
	//

	Scene* solar_system = addScene("solar_system", std::make_unique<Scene>());
	solar_system->addLight(objectManager->getLight("solarSystemSunLight"));
	solar_system->addObject(objectManager->getObject("sun"));
	solar_system->addObject(objectManager->getObject("earth"));
	solar_system->addObject(objectManager->getObject("moon"));
	solar_system->setActiveCamera(objectManager->getCamera("main"));



	//
	// FOREST WITH CLOCK
	//

	Scene* clock_forest = addScene("clock_forest", std::make_unique<Scene>());
	clock_forest->addObject(objectManager->getObject("old_ground"));
	clock_forest->addObject(objectManager->getObject("clock1"));
	clock_forest->addObject(objectManager->getObject("clock2"));
	clock_forest->addObject(objectManager->getObject("trees1"));
	clock_forest->addObject(objectManager->getObject("trees2"));
	clock_forest->addObject(objectManager->getObject("bushes"));
	clock_forest->addObject(objectManager->getObject("grass"));
	clock_forest->setActiveCamera(objectManager->getCamera("main"));



	//
	// SPHERES SCENE
	//

	Scene* spheres = addScene("spheres", std::make_unique<Scene>());
	spheres->addLight(objectManager->getLight("spheres_light"));
	spheres->addObject(objectManager->getObject("spheres_left"));
	spheres->addObject(objectManager->getObject("spheres_right"));
	spheres->addObject(objectManager->getObject("spheres_top"));
	spheres->addObject(objectManager->getObject("spheres_bottom"));
	spheres->setActiveCamera(objectManager->getCamera("main"));





	Scene* forest = addScene("forest", std::make_unique<Scene>());
	Scene* forest_day = addScene("forest_day", std::make_unique<Scene>());

	forest->addObject(objectManager->getObject("ground"));
	forest_day->addObject(objectManager->getObject("ground"));

	forest->skybox = objectManager->getObject("skybox_dark");
	forest_day->skybox = objectManager->getObject("skybox");


	forest_day->addObject(objectManager->getObject("car"));
	forest_day->addObject(objectManager->getObject("carCurve"));
	for (int i = 0; i < 7; i++) {
		forest_day->addObject(objectManager->getObject("controlPoint" + std::to_string(i)));
	}

	forest->addObject(objectManager->getObject("trees"));
	forest_day->addObject(objectManager->getObject("trees"));

	for (int i = 0; i < 20; i++) {
		forest->addObject(objectManager->getObject("firefly" + std::to_string(i)));
		forest->addLight(objectManager->getLight("firefly_light" + std::to_string(i)));
		objectManager->getLight("firefly_light" + std::to_string(i))->attach(forest);
	}

	forest->addLight(objectManager->getLight("flashlight")); // TODO: extract to variable
	objectManager->getLight("flashlight")->getTransform()->attach(objectManager->getLight("flashlight"));
	objectManager->getLight("flashlight")->attach(forest);

	forest_day->addLight(objectManager->getLight("sun"));
	objectManager->getLight("sun")->getTransform()->attach(objectManager->getLight("sun"));
	objectManager->getLight("sun")->attach(forest_day);
	forest_day->addLight(objectManager->getLight("sun2"));
	objectManager->getLight("sun2")->getTransform()->attach(objectManager->getLight("sun2"));
	objectManager->getLight("sun2")->attach(forest_day);

	for (int i = 0; i < 8; i++) {
		forest_day->addObject(objectManager->getObject("reflector" + std::to_string(i)));
		forest->addObject(objectManager->getObject("reflector" + std::to_string(i)));

		forest->addLight(objectManager->getLight("reflector_light" + std::to_string(i)));
		objectManager->getLight("reflector_light" + std::to_string(i))->attach(forest);
	}
	forest_day->addObject(objectManager->getObject("stage"));
	forest->addObject(objectManager->getObject("stage"));


	forest->setActiveCamera(objectManager->getCamera("main"));
	forest_day->setActiveCamera(objectManager->getCamera("main"));


	/*Scene* solar_system = addScene("solar_system", std::make_unique<Scene>());

	Scene* clock = addScene("clock", std::make_unique<Scene>());

	Scene* textured_plane = addScene("textured_plane", std::make_unique<Scene>());
	textured_plane->addObject(objectManager->getObject("textured_plane"));
	textured_plane->setActiveCamera(cameraManager->getCamera("main"));

	Scene* eb408 = addScene("eb408", std::make_unique<Scene>());
	eb408->addObject(objectManager->getObject("shrek1"));
	eb408->addObject(objectManager->getObject("eb408"));
	eb408->addObject(objectManager->getObject("whiteboard"));

	eb408->addObject(objectManager->getObject("table1"));
	eb408->addObject(objectManager->getObject("table2"));
	eb408->addObject(objectManager->getObject("table3"));
	eb408->addObject(objectManager->getObject("table4"));
	eb408->addObject(objectManager->getObject("table5"));
	eb408->addObject(objectManager->getObject("table6"));
	eb408->addObject(objectManager->getObject("table7"));

	eb408->addObject(objectManager->getObject("chair1"));
	eb408->addObject(objectManager->getObject("chair2"));
	eb408->addObject(objectManager->getObject("chair3"));
	eb408->addObject(objectManager->getObject("chair4"));
	eb408->addObject(objectManager->getObject("chair5"));
	eb408->addObject(objectManager->getObject("chair6"));
	eb408->addObject(objectManager->getObject("chair7"));
	eb408->addObject(objectManager->getObject("chair8"));
	eb408->addObject(objectManager->getObject("chair9"));
	eb408->addObject(objectManager->getObject("chair10"));
	eb408->addObject(objectManager->getObject("chair11"));
	eb408->addObject(objectManager->getObject("chair12"));
	eb408->addObject(objectManager->getObject("chair13"));

	eb408->addObject(objectManager->getObject("sphere1"));
	eb408->addObject(objectManager->getObject("sphere2"));

	eb408->skybox = objectManager->getObject("skybox");
	eb408->setActiveCamera(cameraManager->getCamera("main"));*/
}