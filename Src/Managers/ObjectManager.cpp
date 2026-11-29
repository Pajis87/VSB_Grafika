// This file was created by Pavel Brazda - BRA0241

#include "ObjectManager.h"

#include "Car.h"
#include "Clock.h"
#include "Earth.h"
#include "Moon.h"
#include "Sun.h"
#include "../CurveModel.h"
#include "../InstancedDrawableObject.h"
#include "../CustomObjects/Firefly.h"
#include "../CustomObjects/Reflector.h"
#include "../Helpers/Transforms/TransformComposite.h"
#include "../CustomObjects/TriangleSwitched.h"
#include "../Helpers/Transforms/Rotate.h"
#include "../Helpers/Transforms/Translate.h"
#include "../Helpers/Transforms/Scale.h"

#include "../CustomObjects/Triangle.h"

ObjectManager::ObjectManager(ModelManager* modelManager, MaterialManager* materialManager) {
	this->modelManager = modelManager;
	this->materialManager = materialManager;
}

DrawableObject* ObjectManager::getObject(const std::string& name) {
	auto it = this->objects.find(name);
	if (it != this->objects.end()) {
		return it->second.get();
	}
	throw std::invalid_argument("Trying to reference DrawableObject that does not exist. Called getObject with invalid name.");
}

Camera* ObjectManager::getCamera(const std::string& name) {
	auto it = this->cameras.find(name);
	if (it != this->cameras.end()) {
		return it->second.get();
	}
	throw std::invalid_argument("Trying to reference Camera that does not exist. Called getCamera with invalid name.");
}

Light* ObjectManager::getLight(const std::string& name) {
	auto it = this->lights.find(name);
	if (it != this->lights.end()) {
		return it->second.get();
	}
	throw std::invalid_argument("Trying to reference Light that does not exist. Called getLight with invalid name.");
}


DrawableObject* ObjectManager::addObject(const std::string& name, std::unique_ptr<DrawableObject> object) {
	this->objects[name] = std::move(object);
	return this->objects[name].get();
}

Camera* ObjectManager::addCamera(const std::string& name, std::unique_ptr<Camera> camera) {
	this->cameras[name] = std::move(camera);
	return this->cameras[name].get();
}

Light* ObjectManager::addLight(const std::string& name, std::unique_ptr<Light> light) {
	this->lights[name] = std::move(light);
	return this->lights[name].get();
}




void ObjectManager::setupObjects() {

	//
	// PLAYER CAMERA
	//

	auto* mainCameraTransform = new TransformComposite();
	mainCameraTransform->add(new Translate(glm::vec3(0.0f, 1.0f, 5.0f)));
	mainCameraTransform->add(new Rotate(0.0f, glm::vec3(0.0f, 1.0f, 0.0f)));
	mainCameraTransform->add(new Rotate(0.0f, glm::vec3(1.0f, 0.0f, 0.0f)));

	Camera* mainCamera = addCamera("main", std::make_unique<Camera>());
	mainCamera->setTransform(mainCameraTransform);
	mainCameraTransform->attach(mainCamera);



	//
	// TRIANGLES
	//

	addObject("triangle", std::make_unique<Triangle>(
		this->modelManager->getModel("triangle"),
		this->materialManager->getMaterial("basic")
	));
	addObject("triangle_switched", std::make_unique<TriangleSwitched>(
		this->modelManager->getModel("triangle"),
		this->materialManager->getMaterial("basic")
	));



	//
	// SOLAR SYSTEM - SUN, PLANETS AND SUPERMAN
	//

	Light* solarSystemSunLight = addLight("solarSystemSunLight", std::make_unique<Light>(POINT, 1.0));
	DrawableObject* sun = addObject("sun", std::make_unique<Sun>(
		this->modelManager->getModel("sun"),
		this->materialManager->getMaterial("basic"),
		-25.0f,
		-20.0f
		));
	DrawableObject* earth = addObject("earth", std::make_unique<Earth>(
		this->modelManager->getModel("earth"),
		this->materialManager->getMaterial("planet"),
		dynamic_cast<Sun*>(sun),
		23.5f
		));
	addObject("moon", std::make_unique<Moon>(
		this->modelManager->getModel("moon"),
		this->materialManager->getMaterial("planet"),
		dynamic_cast<Sun*>(sun),
		dynamic_cast<Earth*>(earth)
	));



	//
	// FOREST WITH CLOCK
	//

	addObject("old_ground", std::make_unique<DrawableObject>(
		this->modelManager->getModel("old_ground"),
		this->materialManager->getMaterial("selected")
	))->setTransform(new Scale(glm::vec3(50.0, 50.0, 50.0)));

	DrawableObject* clock1 = addObject("clock1", std::make_unique<Clock>(
		this->modelManager->getModel("clock"),
		this->materialManager->getMaterial("clock")
	));
	auto* clock1Transform = new TransformComposite();

	clock1Transform->add(new Translate(glm::vec3(-10.0f, 1.0f, 2.0f)));
	clock1Transform->add(new Rotate(-70, glm::vec3(0.0f, 1.0f, 0.0f)));
	clock1Transform->add(new Rotate(20, glm::vec3(0.0f, 0.0f, 1.0f)));
	clock1Transform->add(new Scale(glm::vec3(-0.8f, 0.8f, 0.8f)));

	clock1->setTransform(clock1Transform);


	DrawableObject* clock2 = addObject("clock2", std::make_unique<Clock>(
		this->modelManager->getModel("clock"),
		this->materialManager->getMaterial("clock")
	));
	auto* clock2Transform = new TransformComposite();

	clock2Transform->add(new Translate(glm::vec3(10.0f, 1.0f, 5.0f)));
	clock2Transform->add(new Rotate(40, glm::vec3(0.0f, 1.0f, 0.0f)));
	clock2Transform->add(new Rotate(-10, glm::vec3(0.0f, 0.0f, 1.0f)));
	clock2Transform->add(new Scale(glm::vec3(-0.6f, 0.6f, 0.6f)));

	clock2->setTransform(clock2Transform);

	std::vector<TransformComponent*> tree1Transforms;
	for (int i = 0; i < 100; i++) {
		const float tree_randomX = (rand() % 10000 - 5000) / 100.0f;
		const float tree_randomZ = (rand() % 10000 - 5000) / 100.0f;
		const float tree_randomRotY = rand() % 360;
		const float tree_randomRotZ = rand() % 10;
		const float tree_randomScale = (rand() % 100 + 40) / 100.0f;

		auto* treeTransform = new TransformComposite();
		treeTransform->add(new Translate(glm::vec3(tree_randomX, 0.0f, tree_randomZ)));
		treeTransform->add(new Rotate(tree_randomRotY, glm::vec3(0.0f, 1.0f, 0.0f)));
		treeTransform->add(new Rotate(tree_randomRotZ, glm::vec3(0.0f, 0.0f, 1.0f)));
		treeTransform->add(new Scale(glm::vec3(tree_randomScale)));
		tree1Transforms.push_back(treeTransform);
	}
	addObject("trees1", std::make_unique<InstancedDrawableObject>(
		this->modelManager->getModel("tree"),
		this->materialManager->getMaterial("tree1"),
		tree1Transforms
	));

	std::vector<TransformComponent*> tree2Transforms;
	for (int i = 0; i < 100; i++) {
		const float tree_randomX = (rand() % 10000 - 5000) / 100.0f;
		const float tree_randomZ = (rand() % 10000 - 5000) / 100.0f;
		const float tree_randomRotY = rand() % 360;
		const float tree_randomScale = (rand() % 90 + 50) / 100.0f;

		auto* treeTransform = new TransformComposite();
		treeTransform->add(new Translate(glm::vec3(tree_randomX, 0.0f, tree_randomZ)));
		treeTransform->add(new Rotate(-90, glm::vec3(1.0f, 0.0f, 0.0f)));
		treeTransform->add(new Rotate(tree_randomRotY, glm::vec3(0.0f, 0.0f, 1.0f)));
		treeTransform->add(new Scale(glm::vec3(tree_randomScale)));
		tree2Transforms.push_back(treeTransform);
	}
	addObject("trees2", std::make_unique<InstancedDrawableObject>(
		this->modelManager->getModel("tree2"),
		this->materialManager->getMaterial("tree2"),
		tree2Transforms
	));

	std::vector<TransformComponent*> bushTransforms;
	for (int i = 0; i < 200; i++) {
		const float bush_randomX = (rand() % 10000 - 5000) / 100.0f;
		const float bush_randomZ = (rand() % 10000 - 5000) / 100.0f;
		const float bush_randomRotY = rand() % 360;
		const float bush_randomScale = (rand() % 220 + 100) / 100.0f;

		auto* bushTransform = new TransformComposite();
		bushTransform->add(new Translate(glm::vec3(bush_randomX, 0.0f, bush_randomZ)));
		bushTransform->add(new Rotate(-90, glm::vec3(1.0f, 0.0f, 0.0f)));
		bushTransform->add(new Rotate(bush_randomRotY, glm::vec3(0.0f, 0.0f, 1.0f)));
		bushTransform->add(new Scale(glm::vec3(bush_randomScale)));
		bushTransforms.push_back(bushTransform);
	}
	addObject("bushes", std::make_unique<InstancedDrawableObject>(
		this->modelManager->getModel("bush"),
		this->materialManager->getMaterial("bush"),
		bushTransforms
	));

	std::vector<TransformComponent*> grassTransforms;
	for (int i = 0; i < 1000; i++) {
		const float grass_randomX = (rand() % 5000 - 2500) / 100.0f;
		const float grass_randomZ = (rand() % 5000 - 2500) / 100.0f;
		const float grass_randomRotY = rand() % 360;
		const float grass_randomScale = (rand() % 200 + 80) / 100.0f;

		auto* grassTransform = new TransformComposite();
		grassTransform->add(new Translate(glm::vec3(grass_randomX, 0.0f, grass_randomZ)));
		grassTransform->add(new Rotate(-90, glm::vec3(1.0f, 0.0f, 0.0f)));
		grassTransform->add(new Rotate(grass_randomRotY, glm::vec3(0.0f, 0.0f, 1.0f)));
		grassTransform->add(new Scale(glm::vec3(grass_randomScale)));
		grassTransforms.push_back(grassTransform);
	}
	addObject("grass", std::make_unique<InstancedDrawableObject>(
		this->modelManager->getModel("grass"),
		this->materialManager->getMaterial("bush"),
		grassTransforms
	));



	//
	// SPHERES
	//

	addLight("spheres_light", std::make_unique<Light>(POINT, 1.0f));

	addObject("spheres_left", std::make_unique<DrawableObject>(
		this->modelManager->getModel("sphere"),
		this->materialManager->getMaterial("phong")
	))->setTransform(new Translate(glm::vec3(-2.0f, 0.0f, 0.0f)));

	addObject("spheres_right", std::make_unique<DrawableObject>(
		this->modelManager->getModel("sphere"),
		this->materialManager->getMaterial("phong")
	))->setTransform(new Translate(glm::vec3(2.0f, 0.0f, 0.0f)));

	addObject("spheres_top", std::make_unique<DrawableObject>(
		this->modelManager->getModel("sphere"),
		this->materialManager->getMaterial("phong")
	))->setTransform(new Translate(glm::vec3(0.0f, 2.0f, 0.0f)));

	addObject("spheres_bottom", std::make_unique<DrawableObject>(
		this->modelManager->getModel("sphere"),
		this->materialManager->getMaterial("phong")
	))->setTransform(new Translate(glm::vec3(0.0f, -2.0f, 0.0f)));







	Light* flashlight = addLight("flashlight", std::make_unique<Light>(SPOT, 3.0));
	flashlight->enabled = false;
	flashlight->spotSize = glm::vec2(10.0f, 25.0f);
	flashlight->setTransform(mainCameraTransform);

	Light * sunLight = addLight("sun", std::make_unique<Light>(DIRECTIONAL, 0.6f));
	sunLight->setTransform(new Rotate(-120, glm::vec3(1.0f, 0.0f, 0.0f)));

	Light * sun2 = addLight("sun2", std::make_unique<Light>(DIRECTIONAL, 0.6f)); // TODO: rename
	sun2->setTransform(new Rotate(80, glm::vec3(1.0f, 0.0f, 0.5f)));

	for (int i = 0; i < 20; i++) {
		Firefly* firefly = dynamic_cast<Firefly*>(addObject("firefly" + std::to_string(i), std::make_unique<Firefly>(
			this->modelManager->getModel("sphere"),
			this->materialManager->getMaterial("basic")
		)));

		Light* firefly_light = addLight("firefly_light" + std::to_string(i), std::make_unique<Light>(POINT, glm::vec3(1.0f, 0.8f, 0.2f), 0.5f));
		firefly_light->setTransform(firefly->getTransform());
		firefly_light->getTransform()->attach(firefly_light);
	}



	addObject("skybox", std::make_unique<DrawableObject>(
		this->modelManager->getModel("skybox"),
		this->materialManager->getMaterial("skybox")
		));
	addObject("skybox_dark", std::make_unique<DrawableObject>(
		this->modelManager->getModel("skybox"),
		this->materialManager->getMaterial("skybox_dark")
	));


	addObject("triangle", std::make_unique<Triangle>(
		this->modelManager->getModel("triangle"),
		this->materialManager->getMaterial("basic")
	));

	addObject("triangle_switched", std::make_unique<TriangleSwitched>(
		this->modelManager->getModel("triangle"),
		this->materialManager->getMaterial("basic")
	));




	DrawableObject* ground = addObject("ground", std::make_unique<DrawableObject>(
		this->modelManager->getModel("ground"),
		this->materialManager->getMaterial("ground")
	));
	ground->setTransform(new Scale(glm::vec3(50.0f, 50.0f, 50.0f)));

	DrawableObject* sphere1 = addObject("sphere1", std::make_unique<DrawableObject>(
		this->modelManager->getModel("sphere"),
		this->materialManager->getMaterial("phong")
	));
	auto* sphereTransform = new TransformComposite();
	sphereTransform->add(new Translate(glm::vec3(3.0f, 0.0f, 0.0f)));
	sphere1->setTransform(sphereTransform);


	// Trees, drawn with a single instanced draw call
	std::vector<TransformComponent*> treeTransforms;
	for (int i = 0; i < 2000; i++) {
		float tree_randomX, tree_randomZ;
		const float holeHalfSize = 10.0f;
		do {
			tree_randomX = (rand() % 10000 - 5000) / 100.0f;
			tree_randomZ = (rand() % 10000 - 5000) / 100.0f;
		} while (std::abs(tree_randomX) < holeHalfSize && std::abs(tree_randomZ) < holeHalfSize);
		float tree_randomRotY = rand() % 360;
		float tree_randomRotZ = rand() % 10;
		float tree_randomScale = (rand() % 100 + 40) / 100.0f;

		auto* treeTransform = new TransformComposite();
		treeTransform->add(new Translate(glm::vec3(tree_randomX, 0.0f, tree_randomZ)));
		treeTransform->add(new Rotate(tree_randomRotY, glm::vec3(0.0f, 1.0f, 0.0f)));
		treeTransform->add(new Rotate(tree_randomRotZ, glm::vec3(1.0f, 0.0f, 0.0f)));
		treeTransform->add(new Scale(glm::vec3(tree_randomScale)));

		treeTransforms.push_back(treeTransform);
	}
	addObject("trees", std::make_unique<InstancedDrawableObject>(
		this->modelManager->getModel("tree3"),
		this->materialManager->getMaterial("tree3"),
		treeTransforms
	));

	auto* stage = addObject("stage", std::make_unique<DrawableObject>(
		this->modelManager->getModel("stage"),
		this->materialManager->getMaterial("phong")
	));

	auto* stageTransform = new TransformComposite();
	stageTransform->add(new Translate(glm::vec3(0.0f, -1.0f, 4.8f)));
	stageTransform->add(new Rotate(-90, glm::vec3(0.0f, 1.0f, 0.0f)));
	stageTransform->add(new Scale(glm::vec3(0.8f)));
	stage->setTransform(stageTransform);


	for (int i = 0; i < 8; i++) {
		auto* reflector = addObject("reflector" + std::to_string(i), std::make_unique<Reflector>(
			this->modelManager->getModel("light"),
			this->materialManager->getMaterial("phong"),
			i
		));

		const float r = (rand() % 100) / 100.0f;
		const float g = (rand() % 100) / 100.0f;
		const float b = (rand() % 100) / 100.0f;

		glm::vec3 color = glm::vec3(r, g, b);
		color = glm::normalize(color);

		Light* reflectorLight = addLight("reflector_light" + std::to_string(i), std::make_unique<Light>(SPOT, color, 20.0f));
		reflectorLight->spotSize = glm::vec2(15, 16);
		reflectorLight->setTransform(reflector->getTransform());
		reflectorLight->getTransform()->attach(reflectorLight);
	}


	std::vector<TransformComponent*> carCurveTransforms;
	carCurveTransforms.push_back(new Translate(glm::vec3(0.0f, 1.0f, 0.0f)));
	carCurveTransforms.push_back(new Translate(glm::vec3(2.0f, 4.0f, 0.0f)));
	carCurveTransforms.push_back(new Translate(glm::vec3(0.0f, 2.0f, 3.0f)));

	carCurveTransforms.push_back(new Translate(glm::vec3(4.0f, 3.0f, 4.0f)));

	carCurveTransforms.push_back(new Translate(glm::vec3(-2.0f, 2.0f, 0.0f)));
	carCurveTransforms.push_back(new Translate(glm::vec3(2.0f, 4.0f, 3.0f)));
	carCurveTransforms.push_back(new Translate(glm::vec3(0.0f, 1.0f, 0.0f)));


	for (int i = 0; i < 7; i++) {
		DrawableObject* controlPoint = addObject("controlPoint" + std::to_string(i), std::make_unique<DrawableObject>(
			this->modelManager->getModel("sphere"),
			this->materialManager->getMaterial("basic"),
			200 + i
		));
		auto* controlPointTransform = new TransformComposite();
		controlPointTransform->add(carCurveTransforms[i]);
		controlPointTransform->add(new Scale(glm::vec3(0.2f)));
		controlPoint->setTransform(controlPointTransform);
	}

	auto* carCurve = new SplineCurve(2, carCurveTransforms, Continuity::C1);

	Model* carCurveModel = this->modelManager->addModel("carCurve", std::make_unique<CurveModel>(
		carCurve,
		static_cast<float>(carCurve->getSegmentCount()),
		200
	));
	addObject("carCurve", std::make_unique<DrawableObject>(
		carCurveModel,
		this->materialManager->getMaterial("basic")
	));

	DrawableObject* car = addObject("car", std::make_unique<Car>(
		this->modelManager->getModel("superman"),
		this->materialManager->getMaterial("phong"),
		carCurve
	));



	/*DrawableObject* texturedPlane = addObject("textured_plane", std::make_unique<DrawableObject>(
		this->modelManager->getModel("textured_plane"),
		this->materialManager->getMaterial("textured")
	));
	texturedPlane->getTransform().add(std::make_unique<Rotate>(-90.0f, glm::vec3(1.0f, 0.0f, 0.0f)));

	DrawableObject* shrek = addObject("shrek1", std::make_unique<DrawableObject>(
		this->modelManager->getModel("shrek"),
		this->materialManager->getMaterial("shrek"),
		1
	));
	shrek->getTransform().add(std::make_unique<Translate>(glm::vec3(-3.0f, -1.5f, 4.0f)));
	shrek->getTransform().add(std::make_unique<Rotate>(90, glm::vec3(0.0f, 1.0f, 0.0f)));

	DrawableObject* eb408 = addObject("eb408", std::make_unique<DrawableObject>(
		this->modelManager->getModel("eb408"),
		this->materialManager->getMaterial("eb408")
	));
	eb408->getTransform().add(std::make_unique<Translate>(glm::vec3(0.0f, -1.5f, 0.0f)));

	DrawableObject* whiteboard = addObject("whiteboard", std::make_unique<DrawableObject>(
		this->modelManager->getModel("whiteboard"),
		this->materialManager->getMaterial("whiteboard")
	));
	whiteboard->getTransform().add(std::make_unique<Translate>(glm::vec3(-3.83f, -1.5f, 3.0f)));
	whiteboard->getTransform().add(std::make_unique<Rotate>(-1, glm::vec3(0.0f, 1.0f, 0.0f)));





	DrawableObject* table1 = addObject("table1", std::make_unique<DrawableObject>(
		this->modelManager->getModel("table"),
		this->materialManager->getMaterial("table")
	));
	table1->getTransform().add(std::make_unique<Translate>(glm::vec3(-1.0f, -1.5f, 1.4f)));
	table1->getTransform().add(std::make_unique<Rotate>(90, glm::vec3(0.0f, 1.0f, 0.0f)));
	table1->getTransform().add(std::make_unique<Scale>(glm::vec3(1.2f, 1.2f, 1.2f)));

	DrawableObject* table2 = addObject("table2", std::make_unique<DrawableObject>(
		this->modelManager->getModel("table"),
		this->materialManager->getMaterial("table")
	));
	table2->getTransform().add(std::make_unique<Translate>(glm::vec3(-1.0f, -1.5f, 3.7f)));
	table2->getTransform().add(std::make_unique<Rotate>(90, glm::vec3(0.0f, 1.0f, 0.0f)));
	table2->getTransform().add(std::make_unique<Scale>(glm::vec3(1.2f, 1.2f, 1.2f)));

	DrawableObject* table3 = addObject("table3", std::make_unique<DrawableObject>(
		this->modelManager->getModel("table"),
		this->materialManager->getMaterial("table")
	));
	table3->getTransform().add(std::make_unique<Translate>(glm::vec3(0.7f, -1.5f, 1.4f)));
	table3->getTransform().add(std::make_unique<Rotate>(90, glm::vec3(0.0f, 1.0f, 0.0f)));
	table3->getTransform().add(std::make_unique<Scale>(glm::vec3(1.2f, 1.2f, 1.2f)));

	DrawableObject* table4 = addObject("table4", std::make_unique<DrawableObject>(
		this->modelManager->getModel("table"),
		this->materialManager->getMaterial("table")
	));
	table4->getTransform().add(std::make_unique<Translate>(glm::vec3(0.7f, -1.5f, 3.7f)));
	table4->getTransform().add(std::make_unique<Rotate>(90, glm::vec3(0.0f, 1.0f, 0.0f)));
	table4->getTransform().add(std::make_unique<Scale>(glm::vec3(1.2f, 1.2f, 1.2f)));


	DrawableObject* table5 = addObject("table5", std::make_unique<DrawableObject>(
		this->modelManager->getModel("table"),
		this->materialManager->getMaterial("table")
	));
	table5->getTransform().add(std::make_unique<Translate>(glm::vec3(2.4f, -1.5f, 1.4f)));
	table5->getTransform().add(std::make_unique<Rotate>(90, glm::vec3(0.0f, 1.0f, 0.0f)));
	table5->getTransform().add(std::make_unique<Scale>(glm::vec3(1.2f, 1.2f, 1.2f)));

	DrawableObject* table6 = addObject("table6", std::make_unique<DrawableObject>(
		this->modelManager->getModel("table"),
		this->materialManager->getMaterial("table")
	));
	table6->getTransform().add(std::make_unique<Translate>(glm::vec3(2.4f, -1.5f, 3.7f)));
	table6->getTransform().add(std::make_unique<Rotate>(90, glm::vec3(0.0f, 1.0f, 0.0f)));
	table6->getTransform().add(std::make_unique<Scale>(glm::vec3(1.2f, 1.2f, 1.2f)));

	DrawableObject* table7 = addObject("table7", std::make_unique<DrawableObject>(
		this->modelManager->getModel("table"),
		this->materialManager->getMaterial("table")
	));
	table7->getTransform().add(std::make_unique<Translate>(glm::vec3(-2.2f, -1.5f, 1.5f)));
	table7->getTransform().add(std::make_unique<Rotate>(-90, glm::vec3(0.0f, 1.0f, 0.0f)));
	table7->getTransform().add(std::make_unique<Scale>(glm::vec3(1.2f, 1.2f, 1.2f)));





	DrawableObject* chair1 = addObject("chair1", std::make_unique<DrawableObject>(
		this->modelManager->getModel("chair"),
		this->materialManager->getMaterial("chair")
	));
	chair1->getTransform().add(std::make_unique<Translate>(glm::vec3(-2.8f, -1.5f, 1.6f)));
	chair1->getTransform().add(std::make_unique<Rotate>(90, glm::vec3(0.0f, 1.0f, 0.0f)));
	chair1->getTransform().add(std::make_unique<Scale>(glm::vec3(1.2f, 1.2f, 1.2f)));

	DrawableObject* chair2 = addObject("chair2", std::make_unique<DrawableObject>(
		this->modelManager->getModel("chair"),
		this->materialManager->getMaterial("chair")
	));
	chair2->getTransform().add(std::make_unique<Translate>(glm::vec3(-0.4f, -1.5f, 1.0f)));
	chair2->getTransform().add(std::make_unique<Rotate>(-90, glm::vec3(0.0f, 1.0f, 0.0f)));
	chair2->getTransform().add(std::make_unique<Scale>(glm::vec3(1.2f, 1.2f, 1.2f)));

	DrawableObject* chair3 = addObject("chair3", std::make_unique<DrawableObject>(
		this->modelManager->getModel("chair"),
		this->materialManager->getMaterial("chair")
	));
	chair3->getTransform().add(std::make_unique<Translate>(glm::vec3(-0.4f, -1.5f, 2.0f)));
	chair3->getTransform().add(std::make_unique<Rotate>(-90, glm::vec3(0.0f, 1.0f, 0.0f)));
	chair3->getTransform().add(std::make_unique<Scale>(glm::vec3(1.2f, 1.2f, 1.2f)));

	DrawableObject* chair4 = addObject("chair4", std::make_unique<DrawableObject>(
		this->modelManager->getModel("chair"),
		this->materialManager->getMaterial("chair")
	));
	chair4->getTransform().add(std::make_unique<Translate>(glm::vec3(-0.4f, -1.5f, 3.3f)));
	chair4->getTransform().add(std::make_unique<Rotate>(-90, glm::vec3(0.0f, 1.0f, 0.0f)));
	chair4->getTransform().add(std::make_unique<Scale>(glm::vec3(1.2f, 1.2f, 1.2f)));

	DrawableObject* chair5 = addObject("chair5", std::make_unique<DrawableObject>(
		this->modelManager->getModel("chair"),
		this->materialManager->getMaterial("chair")
	));
	chair5->getTransform().add(std::make_unique<Translate>(glm::vec3(-0.4f, -1.5f, 4.3f)));
	chair5->getTransform().add(std::make_unique<Rotate>(-90, glm::vec3(0.0f, 1.0f, 0.0f)));
	chair5->getTransform().add(std::make_unique<Scale>(glm::vec3(1.2f, 1.2f, 1.2f)));

	DrawableObject* chair6 = addObject("chair6", std::make_unique<DrawableObject>(
		this->modelManager->getModel("chair"),
		this->materialManager->getMaterial("chair")
	));
	chair6->getTransform().add(std::make_unique<Translate>(glm::vec3(1.3f, -1.5f, 1.0f)));
	chair6->getTransform().add(std::make_unique<Rotate>(-90, glm::vec3(0.0f, 1.0f, 0.0f)));
	chair6->getTransform().add(std::make_unique<Scale>(glm::vec3(1.2f, 1.2f, 1.2f)));

	DrawableObject* chair7 = addObject("chair7", std::make_unique<DrawableObject>(
		this->modelManager->getModel("chair"),
		this->materialManager->getMaterial("chair")
	));
	chair7->getTransform().add(std::make_unique<Translate>(glm::vec3(1.3f, -1.5f, 2.0f)));
	chair7->getTransform().add(std::make_unique<Rotate>(-90, glm::vec3(0.0f, 1.0f, 0.0f)));
	chair7->getTransform().add(std::make_unique<Scale>(glm::vec3(1.2f, 1.2f, 1.2f)));

	DrawableObject* chair8 = addObject("chair8", std::make_unique<DrawableObject>(
		this->modelManager->getModel("chair"),
		this->materialManager->getMaterial("chair")
	));
	chair8->getTransform().add(std::make_unique<Translate>(glm::vec3(1.3f, -1.5f, 3.3f)));
	chair8->getTransform().add(std::make_unique<Rotate>(-90, glm::vec3(0.0f, 1.0f, 0.0f)));
	chair8->getTransform().add(std::make_unique<Scale>(glm::vec3(1.2f, 1.2f, 1.2f)));

	DrawableObject* chair9 = addObject("chair9", std::make_unique<DrawableObject>(
		this->modelManager->getModel("chair"),
		this->materialManager->getMaterial("chair")
	));
	chair9->getTransform().add(std::make_unique<Translate>(glm::vec3(1.3f, -1.5f, 4.3f)));
	chair9->getTransform().add(std::make_unique<Rotate>(-90, glm::vec3(0.0f, 1.0f, 0.0f)));
	chair9->getTransform().add(std::make_unique<Scale>(glm::vec3(1.2f, 1.2f, 1.2f)));

	DrawableObject* chair10 = addObject("chair10", std::make_unique<DrawableObject>(
		this->modelManager->getModel("chair"),
		this->materialManager->getMaterial("chair")
	));
	chair10->getTransform().add(std::make_unique<Translate>(glm::vec3(3.0f, -1.5f, 1.0f)));
	chair10->getTransform().add(std::make_unique<Rotate>(-90, glm::vec3(0.0f, 1.0f, 0.0f)));
	chair10->getTransform().add(std::make_unique<Scale>(glm::vec3(1.2f, 1.2f, 1.2f)));

	DrawableObject* chair11 = addObject("chair11", std::make_unique<DrawableObject>(
		this->modelManager->getModel("chair"),
		this->materialManager->getMaterial("chair")
	));
	chair11->getTransform().add(std::make_unique<Translate>(glm::vec3(3.0f, -1.5f, 2.0f)));
	chair11->getTransform().add(std::make_unique<Rotate>(-90, glm::vec3(0.0f, 1.0f, 0.0f)));
	chair11->getTransform().add(std::make_unique<Scale>(glm::vec3(1.2f, 1.2f, 1.2f)));

	DrawableObject* chair12 = addObject("chair12", std::make_unique<DrawableObject>(
		this->modelManager->getModel("chair"),
		this->materialManager->getMaterial("chair")
	));
	chair12->getTransform().add(std::make_unique<Translate>(glm::vec3(3.0f, -1.5f, 3.3f)));
	chair12->getTransform().add(std::make_unique<Rotate>(-90, glm::vec3(0.0f, 1.0f, 0.0f)));
	chair12->getTransform().add(std::make_unique<Scale>(glm::vec3(1.2f, 1.2f, 1.2f)));

	DrawableObject* chair13 = addObject("chair13", std::make_unique<DrawableObject>(
		this->modelManager->getModel("chair"),
		this->materialManager->getMaterial("chair")
	));
	chair13->getTransform().add(std::make_unique<Translate>(glm::vec3(3.0f, -1.5f, 4.3f)));
	chair13->getTransform().add(std::make_unique<Rotate>(-90, glm::vec3(0.0f, 1.0f, 0.0f)));
	chair13->getTransform().add(std::make_unique<Scale>(glm::vec3(1.2f, 1.2f, 1.2f)));


	DrawableObject* sphere1 = addObject("sphere1", std::make_unique<DrawableObject>(
		this->modelManager->getModel("sphere"),
		this->materialManager->getMaterial("phong")
	));
	sphere1->getTransform().add(std::make_unique<Translate>(glm::vec3(0.0f, -0.5f, 3.3f)));
	sphere1->getTransform().add(std::make_unique<Scale>(glm::vec3(0.7f, 0.7f, 0.7f)));

	DrawableObject* sphere2 = addObject("sphere2", std::make_unique<DrawableObject>(
		this->modelManager->getModel("sphere"),
		this->materialManager->getMaterial("phong")
	));
	sphere2->getTransform().add(std::make_unique<Translate>(glm::vec3(1.0f, -0.2f, 4.3f)));
	sphere2->getTransform().add(std::make_unique<Scale>(glm::vec3(0.7f, 0.7f, 0.7f)));







	*/
}
