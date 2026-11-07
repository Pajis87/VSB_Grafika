// This file was created by Pavel Brazda - BRA0241

#include "Application.h"
#include "CustomObjects/Triangle.h"
#include "CustomObjects/TriangleSwitched.h"
#include "CustomObjects/Sun.h"
#include "CustomObjects/Earth.h"
#include "CustomObjects/Moon.h"
#include "CustomObjects/Superman.h"
#include "CustomObjects/Clock.h"
#include "Assets/models/sphere.h"
#include "Assets/models/tree.h"
#include "Assets/models/tree2.h"
#include "Assets/models/bush.h"
#include "Assets/models/grass.h"
#include "Assets/models/earth.h"
#include "Assets/models/superman.h"
#include "Assets/models/sun.h"
#include "Assets/models/moon.h"
#include "Assets/models/login.h"
#include "Assets/models/clock.h"
#include "Rotation.h"
#include "Translation.h"
#include "Camera.h"
#include "Scale.h"

Application* Application::instance = nullptr;
Application* Application::getInstance() {
	if (instance == nullptr) {
		instance = new Application();
	}
	return instance;
}

Application::Application() : window(nullptr), activeScene(nullptr) {}

int Application::init(int width, int height, const char* title) {
	srand(time(NULL));
	// Initialize GLFW
	if (!glfwInit())
		exit(EXIT_FAILURE);

	//Initialization of a specific version
	//glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	//glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	//glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
	//glfwWindowHint(GLFW_OPENGL_PROFILE,
	//GLFW_OPENGL_CORE_PROFILE);


	window = glfwCreateWindow(width, height, title, NULL, NULL);
	windowAspect = (float)width / (float)height;
	if (!window) {
		glfwTerminate();
		exit(EXIT_FAILURE);
	}

	glfwMakeContextCurrent(window);
	glfwSwapInterval(1);

	// Initialize GLAD and load OpenGL function pointers
	if (!gladLoadGL((GLADloadfunc)glfwGetProcAddress)) {
		printf("GLAD initialization failed\n");
		return -1;
	}

	// Get version info
	printf("OpenGL Version: %s\n", glGetString(GL_VERSION));
	printf("Vendor %s\n", glGetString(GL_VENDOR));
	printf("Renderer %s\n", glGetString(GL_RENDERER));
	printf("GLSL %s\n", glGetString(GL_SHADING_LANGUAGE_VERSION));
	int major, minor, revision;
	glfwGetVersion(&major, &minor, &revision);
	printf("Using GLFW %i.%i.%i\n", major, minor, revision);



	glEnable(GL_DEPTH_TEST);

	return 0;
}


void Application::addKeyCallback(GLFWkeyfun callback) {
	glfwSetKeyCallback(window, callback);
}

GLFWwindow* Application::getWindow() {
	return window;
}


void Application::setActiveScene(Scene* scene) {
	this->activeScene = scene;
	this->activeScene->startGameObjects();
}

void Application::startFrame() {
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	//glClearColor(0.4f, 0.7f, 1.0f, 1.0f);
}

void Application::endFrame() {
	if (this->activeScene != nullptr) {
		this->activeScene->updateGameObjects();

		this->activeScene->draw();
	}

	glfwSwapBuffers(window);
	glfwPollEvents();
}


bool Application::running() {
	return !glfwWindowShouldClose(window);
}


void Application::run() {
	while (this->running()) {
		this->startFrame();

		if (forwardSpeed != 0.0) {
			cameras["main"]->moveForward(glm::vec3(0.0, 0.0, forwardSpeed));
		}
		if (rightSpeed != 0.0) {
			cameras["main"]->moveForward(glm::vec3(rightSpeed, 0.0, 0.0));
		}

		this->endFrame();
	}
}






void Application::createScenes() {
	Scene* triangle = new Scene();
	scenes["triangle"] = triangle;
	scenes["triangle_switched"] = new Scene();
	scenes["sphere"] = new Scene();
	scenes["forest"] = new Scene();
	scenes["solar_system"] = new Scene();
	scenes["login"] = new Scene();
	scenes["clock"] = new Scene();


	scenes["textured_plane"] = new Scene();

	this->setActiveScene(triangle);
}

void Application::setupCameras() {
	cameras["main"] = new Camera();
	subscribe(cameras["main"]);
}

void Application::setupShaders() {
	shaderPrograms["basic"] = new ShaderProgram("Assets/shaders/basic.vert", "Assets/shaders/basic.frag");
	shaderPrograms["green"] = new ShaderProgram("Assets/shaders/basic.vert", "Assets/shaders/green.frag");
	shaderPrograms["bush"] = new ShaderProgram("Assets/shaders/bush.vert", "Assets/shaders/basic.frag");
	shaderPrograms["tree"] = new ShaderProgram("Assets/shaders/tree.vert", "Assets/shaders/basic.frag");
	shaderPrograms["tree2"] = new ShaderProgram("Assets/shaders/tree2.vert", "Assets/shaders/basic.frag");
	shaderPrograms["gray"] = new ShaderProgram("Assets/shaders/basic.vert", "Assets/shaders/gray.frag");
	shaderPrograms["clock"] = new ShaderProgram("Assets/shaders/clock.vert", "Assets/shaders/basic.frag");


	shaderPrograms["ambient"] = new ShaderProgram("Assets/shaders/basic.vert", "Assets/shaders/basic.frag");
	shaderPrograms["diffuse"] = new ShaderProgram("Assets/shaders/diffuse.vert", "Assets/shaders/diffuse.frag");
	shaderPrograms["phong"] = new ShaderProgram("Assets/shaders/phong.vert", "Assets/shaders/phong.frag");
<<<<<<< HEAD
	shaderPrograms["blinnphong"] = new ShaderProgram("Assets/shaders/blinnphong.vert", "Assets/shaders/blinnphong.frag");
=======
	shaderPrograms["textured"] = new ShaderProgram("Assets/shaders/textured.vert", "Assets/shaders/textured.frag");
>>>>>>> 1bc854873d1c6c59403ac2103ed5dda84ad894ef
}

void Application::setupModels() {
	float points[] = {
		0.0f, 0.5f, 0.0f, 1.0f, 0.0f, 0.0f,
		0.5f, -0.5f, 0.0f, 0.0f, 1.0f, 0.0f,
		-0.5f, -0.5f, 0.0f, 0.0f, 0.0f, 1.0f
	};

	models["triangle"] = new Model(points, { 3, 3 });
	models["sphere"] = new Model(sphere, { 3, 3, 3 });
	models["tree"] = new Model(tree, { 3, 3 });
	models["tree2"] = new Model(tree2, { 3, 3 });
	models["bush"] = new Model(bush, { 3, 3 });
	models["grass"] = new Model(grass, { 3, 3 });
	models["sun"] = new Model(sun, { 3, 3, 3 });
	models["earth"] = new Model(earth, { 3, 3, 3 });
	models["superman"] = new Model(superman, { 3, 3, 3 });
	models["moon"] = new Model(moon, { 3, 3, 3 });
	models["login"] = new Model(login, { 3, 3, 3 });
	models["clock"] = new Model(clockModel, { 3, 3, 3 });


	float forestGroundPoints[] = {
		-1.0f, 0.0f, -1.0f, 0.0, 0.0, 0.0,
		1.0f, 0.0f, -1.0f, 0.0, 0.0, 0.0,
		1.0f, 0.0f, 1.0f, 0.0, 0.0, 0.0,
		1.0f, 0.0f, 1.0f, 0.0, 0.0, 0.0,
		-1.0f, 0.0f, 1.0f, 0.0, 0.0, 0.0,
		-1.0f, 0.0f, -1.0f, 0.0, 0.0, 0.0
	};


	models["ground"] = new Model(forestGroundPoints, { 3, 3 });

	const float textured_plane_points[] = {
		1.0f, 0.0f, 1.0f,   0.0f, 1.0f, 0.0f,   0.0f, 0.0f,
		1.0f, 0.0f,-1.0f,   0.0f, 1.0f, 0.0f,   1.0f, 0.0f,
	   -1.0f, 0.0f,-1.0f,   0.0f, 1.0f, 0.0f,   1.0f, 1.0f,

	   -1.0f, 0.0f, 1.0f,   0.0f, 1.0f, 0.0f,   0.0f, 1.0f,
		1.0f, 0.0f, 1.0f,   0.0f, 1.0f, 0.0f,   0.0f, 0.0f,
	   -1.0f, 0.0f,-1.0f,   0.0f, 1.0f, 0.0f,   1.0f, 1.0f
	};
	models["textured_plane"] = new Model(textured_plane_points, { 3, 3, 2 });
}

void Application::setupDrawableObjects() {
	DrawableObject* small_login = new DrawableObject(models["login"], shaderPrograms["phong"]);
	small_login->transform.add(new Translation(glm::vec3(0.8f, -0.9f, -0.8f)));
	small_login->transform.add(new Scale(glm::vec3(0.25f, 0.25f, 0.25f)));
	drawableObjects["login"] = small_login;

	// Triangle scene
	DrawableObject* triangle = new Triangle(models["triangle"], shaderPrograms["basic"]);
	drawableObjects["triangle"] = triangle;
	scenes["triangle"]->addObject(triangle);
	scenes["triangle"]->addObject(small_login);

	// Triangle switched scene
	DrawableObject* triangleSwitched = new TriangleSwitched(models["triangle"], shaderPrograms["basic"]);
	drawableObjects["triangle_switched"] = triangleSwitched;
	scenes["triangle_switched"]->addObject(triangleSwitched);
	scenes["triangle_switched"]->addObject(small_login);

	//Sphere scene
	DrawableObject* sphere = new DrawableObject(models["sphere"], shaderPrograms["phong"]);
	sphere->transform.add(new Translation(glm::vec3(-2.0f, 0.0f, 0.0f)));
	drawableObjects["sphere"] = sphere;
	scenes["sphere"]->addObject(sphere);

	DrawableObject* sphere2 = new DrawableObject(models["sphere"], shaderPrograms["phong"]);
	sphere2->transform.add(new Translation(glm::vec3(2.0f, 0.0f, 0.0f)));
	drawableObjects["sphere2"] = sphere2;
	scenes["sphere"]->addObject(sphere2);

	DrawableObject* sphere3 = new DrawableObject(models["sphere"], shaderPrograms["phong"]);
	sphere3->transform.add(new Translation(glm::vec3(0.0f, 2.0f, 0.0f)));
	drawableObjects["sphere3"] = sphere3;
	scenes["sphere"]->addObject(sphere3);

	DrawableObject* sphere4 = new DrawableObject(models["sphere"], shaderPrograms["phong"]);
	sphere4->transform.add(new Translation(glm::vec3(0.0f, -2.0f, 0.0f)));
	drawableObjects["sphere4"] = sphere4;
	scenes["sphere"]->addObject(sphere4);

	scenes["sphere"]->addObject(small_login);

	//Forest scene
	DrawableObject* ground = new DrawableObject(models["ground"], shaderPrograms["green"]);
	ground->transform.add(new Translation(glm::vec3(0.0, -1.0, 0.0)));
	ground->transform.add(new Scale(glm::vec3(50.0, 50.0, 50.0)));
	drawableObjects["ground"] = ground;
	scenes["forest"]->addObject(ground);

	DrawableObject* clock1 = new Clock(models["clock"], shaderPrograms["clock"]);
	clock1->transform.add(new Translation(glm::vec3(-10.0f, 0.0f, 2.0f)));
	clock1->transform.add(new Rotation(-70, glm::vec3(0.0f, 1.0f, 0.0f)));
	clock1->transform.add(new Rotation(20, glm::vec3(0.0f, 0.0f, 1.0f)));
	clock1->transform.add(new Scale(glm::vec3(-0.8f, 0.8f, 0.8f)));
	drawableObjects["clock1"] = clock1;
	scenes["forest"]->addObject(clock1);

	DrawableObject* clock2 = new Clock(models["clock"], shaderPrograms["clock"]);
	clock2->transform.add(new Translation(glm::vec3(10.0f, 0.0f, 5.0f)));
	clock2->transform.add(new Rotation(40, glm::vec3(0.0f, 1.0f, 0.0f)));
	clock2->transform.add(new Rotation(-10, glm::vec3(0.0f, 0.0f, 1.0f)));
	clock2->transform.add(new Scale(glm::vec3(-0.6f, 0.6f, 0.6f)));
	drawableObjects["clock2"] = clock2;
	scenes["forest"]->addObject(clock2);

	for (int i = 0; i < 100; i++) {
		float tree_randomX = (rand() % 10000 - 5000) / 100.0f;
		float tree_randomZ = (rand() % 10000 - 5000) / 100.0f;
		float tree_randomRotY = rand() % 360;
		float tree_randomRotZ = rand() % 10;
		float tree_randomScale = (rand() % 100 + 40) / 100.0f;

		DrawableObject* tree = new DrawableObject(models["tree"], shaderPrograms["tree"]);
		tree->transform.add(new Translation(glm::vec3(tree_randomX, -1.0f, tree_randomZ)));
		tree->transform.add(new Rotation(tree_randomRotY, glm::vec3(0.0f, 1.0f, 0.0f)));
		tree->transform.add(new Rotation(tree_randomRotZ, glm::vec3(0.0f, 0.0f, 1.0f)));
		tree->transform.add(new Scale(glm::vec3(tree_randomScale, tree_randomScale, tree_randomScale)));
		drawableObjects["tree_" + std::to_string(i)] = tree;
		scenes["forest"]->addObject(tree);
	}

	for (int i = 0; i < 100; i++) {
		float tree_randomX = (rand() % 10000 - 5000) / 100.0f;
		float tree_randomZ = (rand() % 10000 - 5000) / 100.0f;
		float tree_randomRotY = rand() % 360;
		float tree_randomScale = (rand() % 90 + 50) / 100.0f;

		DrawableObject* tree = new DrawableObject(models["tree2"], shaderPrograms["tree2"]);
		tree->transform.add(new Translation(glm::vec3(tree_randomX, -1.0f, tree_randomZ)));
		tree->transform.add(new Rotation(-90, glm::vec3(1.0f, 0.0f, 0.0f)));
		tree->transform.add(new Rotation(tree_randomRotY, glm::vec3(0.0f, 0.0f, 1.0f)));
		tree->transform.add(new Scale(glm::vec3(tree_randomScale, tree_randomScale, tree_randomScale)));
		drawableObjects["tree2_" + std::to_string(i)] = tree;
		scenes["forest"]->addObject(tree);
	}

	for (int i = 0; i < 200; i++) {
		float bush_randomX = (rand() % 10000 - 5000) / 100.0f;
		float bush_randomZ = (rand() % 10000 - 5000) / 100.0f;
		float bush_randomRotY = rand() % 360;
		float bush_randomScale = (rand() % 220 + 100) / 100.0f;

		DrawableObject* bush = new DrawableObject(models["bush"], shaderPrograms["bush"]);
		bush->transform.add(new Translation(glm::vec3(bush_randomX, -1.0f, bush_randomZ)));
		bush->transform.add(new Rotation(-90, glm::vec3(1.0f, 0.0f, 0.0f)));
		bush->transform.add(new Rotation(bush_randomRotY, glm::vec3(0.0f, 0.0f, 1.0f)));
		bush->transform.add(new Scale(glm::vec3(bush_randomScale, bush_randomScale, bush_randomScale)));
		drawableObjects["bush_" + std::to_string(i)] = bush;
		scenes["forest"]->addObject(bush);
	}

	for (int i = 0; i < 1000; i++) {
		float bush_randomX = (rand() % 5000 - 2500) / 100.0f;
		float bush_randomZ = (rand() % 5000 - 2500) / 100.0f;
		float bush_randomRotY = rand() % 360;
		float bush_randomScale = (rand() % 200 + 80) / 100.0f;

		DrawableObject* bush = new DrawableObject(models["grass"], shaderPrograms["bush"]);
		bush->transform.add(new Translation(glm::vec3(bush_randomX, -1.0f, bush_randomZ)));
		bush->transform.add(new Rotation(-90, glm::vec3(1.0f, 0.0f, 0.0f)));
		bush->transform.add(new Rotation(bush_randomRotY, glm::vec3(0.0f, 0.0f, 1.0f)));
		bush->transform.add(new Scale(glm::vec3(bush_randomScale, bush_randomScale, bush_randomScale)));
		drawableObjects["grass_" + std::to_string(i)] = bush;
		scenes["forest"]->addObject(bush);
	}
	scenes["forest"]->addObject(small_login);

	//Solar system scene
	DrawableObject* sun = new Sun(models["sun"], shaderPrograms["ambient"], -25.0f, -20.0f);
	drawableObjects["sun"] = sun;
	scenes["solar_system"]->addObject(sun);

	DrawableObject* earth = new Earth(models["earth"], shaderPrograms["phong"], (Sun*)sun, 23.5f);
	drawableObjects["earth"] = earth;
	scenes["solar_system"]->addObject(earth);

	DrawableObject* moon = new Moon(models["moon"], shaderPrograms["phong"], (Sun*)sun, (Earth*)earth);
	drawableObjects["moon"] = moon;
	scenes["solar_system"]->addObject(moon);
	scenes["solar_system"]->addObject(small_login);

	DrawableObject* superman = new Superman(models["superman"], shaderPrograms["phong"]);
	drawableObjects["superman"] = superman;
	scenes["solar_system"]->addObject(superman);

	//Login scene
	DrawableObject* login = new DrawableObject(models["login"], shaderPrograms["gray"]);
	login->transform.add(new Scale(glm::vec3(0.5f, 0.5f, 0.5f)));
	drawableObjects["login"] = login;
	scenes["login"]->addObject(login);

	//Clock scene
	DrawableObject* singleClock = new Clock(models["clock"], shaderPrograms["clock"]);
	singleClock->transform.add(new Rotation(180, glm::vec3(0.0f, 1.0f, 0.0f)));
	singleClock->transform.add(new Scale(glm::vec3(-0.8f, 0.8f, 0.8f)));
	drawableObjects["singleClock"] = singleClock;
	scenes["clock"]->addObject(singleClock);



	DrawableObject* textured_plane = new DrawableObject(models["textured_plane"], shaderPrograms["textured"]);
	textured_plane->transform.add(new Rotation(90, glm::vec3(1.0, 0.0, 0.0)));
	drawableObjects["textured_plane"] = textured_plane;
	scenes["textured_plane"]->addObject(textured_plane);

	int text_width, text_height, channels;
	stbi_set_flip_vertically_on_load(true);
	unsigned char* data = stbi_load("Assets/textures/wooden_floor.jpg", &text_width, &text_height, &channels, 4);
	if (!data) {
		std::cerr << "Error loading texture: Assets/textures/wooden_floor.jpg" << std::endl;
	}
	glActiveTexture(GL_TEXTURE0);
	GLuint tex;
	glGenTextures(1, &tex);
	glBindTexture(GL_TEXTURE_2D, tex);

	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, text_width, text_height, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);
	glGenerateMipmap(GL_TEXTURE_2D);

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

	stbi_image_free(data);

	//Set texture unit to fragment shader
	shaderPrograms["textured"]->setVariable("textureUnitID", 0);
	
}

void Application::setupScenes() {
	scenes["triangle"]->setActiveCamera(cameras["main"]);
	scenes["triangle_switched"]->setActiveCamera(cameras["main"]);
	scenes["sphere"]->setActiveCamera(cameras["main"]);
	scenes["forest"]->setActiveCamera(cameras["main"]);
	scenes["solar_system"]->setActiveCamera(cameras["main"]);
	scenes["login"]->setActiveCamera(cameras["main"]);
	scenes["clock"]->setActiveCamera(cameras["main"]);
	scenes["textured_plane"]->setActiveCamera(cameras["main"]);
}






void keyCallbackCaller(GLFWwindow* window, int key, int scancode, int action, int mods) {
	Application::getInstance()->keyCallback(window, key, scancode, action, mods);
}

void mouseButtonCallbackCaller(GLFWwindow* window, int button, int action, int mods) {
	Application::getInstance()->mouseButtonCallback(window, button, action, mods);
}

void cursorPositionCallbackCaller(GLFWwindow* window, double xpos, double ypos) {
	Application::getInstance()->cursorPositionCallback(window, xpos, ypos);
}

void windowResizecallbackCaller(GLFWwindow* window, int width, int height) {
	Application::getInstance()->windowResizeCallback(window, width, height);
}



void Application::setupCallbacks() {
	glfwSetKeyCallback(window, keyCallbackCaller);
	glfwSetMouseButtonCallback(window, mouseButtonCallbackCaller);
	glfwSetCursorPosCallback(window, cursorPositionCallbackCaller);
	glfwSetFramebufferSizeCallback(window, windowResizecallbackCaller);
}



void Application::keyCallback(GLFWwindow* window, int key, int scancode, int action, int mods) {
	if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS) {
		glfwSetWindowShouldClose(window, GL_TRUE);
	}

	if (key == GLFW_KEY_1 && action == GLFW_PRESS) {
		setActiveScene(scenes.at("triangle"));
	}

	if (key == GLFW_KEY_2 && action == GLFW_PRESS) {
		setActiveScene(scenes.at("triangle_switched"));
	}

	if (key == GLFW_KEY_3 && action == GLFW_PRESS) {
		setActiveScene(scenes.at("sphere"));
	}

	if (key == GLFW_KEY_4 && action == GLFW_PRESS) {
		setActiveScene(scenes.at("forest"));
	}

	if (key == GLFW_KEY_5 && action == GLFW_PRESS) {
		setActiveScene(scenes.at("solar_system"));
	}

	if (key == GLFW_KEY_6 && action == GLFW_PRESS) {
		setActiveScene(scenes.at("login"));
	}

	if (key == GLFW_KEY_7 && action == GLFW_PRESS) {
		setActiveScene(scenes.at("clock"));
	}

	if (key == GLFW_KEY_8 && action == GLFW_PRESS) {
		setActiveScene(scenes.at("textured_plane"));
	}

	if (key == GLFW_KEY_W && action == GLFW_PRESS) {
		forwardSpeed += 0.05f;
	}
	if (key == GLFW_KEY_S && action == GLFW_PRESS) {
		forwardSpeed -= 0.05f;
	}
	if (key == GLFW_KEY_D && action == GLFW_PRESS) {
		rightSpeed += 0.05f;
	}
	if (key == GLFW_KEY_A && action == GLFW_PRESS) {
		rightSpeed -= 0.05f;
	}

	if (key == GLFW_KEY_W && action == GLFW_RELEASE) {
		forwardSpeed -= 0.05f;
	}
	if (key == GLFW_KEY_S && action == GLFW_RELEASE) {
		forwardSpeed += 0.05f;
	}
	if (key == GLFW_KEY_D && action == GLFW_RELEASE) {
		rightSpeed -= 0.05f;
	}
	if (key == GLFW_KEY_A && action == GLFW_RELEASE) {
		rightSpeed += 0.05f;
	}
}

void Application::mouseButtonCallback(GLFWwindow* window, int button, int action, int mods) {
	if (button == GLFW_MOUSE_BUTTON_RIGHT && action == GLFW_PRESS) {
		rightMouseButtonDown = true;
	}
	if (button == GLFW_MOUSE_BUTTON_RIGHT && action == GLFW_RELEASE) {
		rightMouseButtonDown = false;
	}
}

void Application::cursorPositionCallback(GLFWwindow* window, double xpos, double ypos) {
	float offsetX = lastCursorX - xpos;
	float offsetY = lastCursorY - ypos;

	if (rightMouseButtonDown) {
		cameras["main"]->addRotationOffset(glm::vec3(-offsetY * 0.1f, offsetX * 0.1f, 0.0f));
	}

	lastCursorX = xpos;
	lastCursorY = ypos;
}


void Application::windowResizeCallback(GLFWwindow* window, int width, int height) {
	if (width == 0 || height == 0) return;

	glViewport(0, 0, width, height);
	windowAspect = (float)width / (float)height;
	notifySubscribers();
}

void Application::subscribe(Listener* subsriber) {
	subscribers.push_back(subsriber);
}

void Application::notifySubscribers() {
	for (Listener* subscriber : subscribers) {
		subscriber->update();
	}
}