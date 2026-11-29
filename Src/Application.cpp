// This file was created by Pavel Brazda - BRA0241

#include "Application.h"
#include "Helpers/Transforms/Translate.h"
#include "CustomObjects/MovingSuperman.h"


int test = 2;
int last_index = 2;
std::string last = "";
DrawableObject *selectedObject = nullptr;
glm::vec3 pointA(0.0f, 0.0f, 0.0f);
glm::vec3 pointB(0.0f, 0.0f, 0.0f);
std::string mode = "PLACE";

DrawableObject* movedControlPoint = nullptr; // TODO: move all of these somewhere where it makes sense

Application* Application::instance = nullptr;
Application* Application::getInstance() {
	if (instance == nullptr) {
		instance = new Application();
	}
	return instance;
}

Application::Application() {
	this->window = nullptr;

	this->modelManager = ModelManager();
	this->shaderProgramManager = ShaderProgramManager();
	this->textureManager = TextureManager();
	this->materialManager = MaterialManager(&this->shaderProgramManager, &this->textureManager);
	this->objectManager = ObjectManager(&this->modelManager, &this->materialManager);
	this->sceneManager = SceneManager(&this->objectManager);
}

int Application::init(int width, int height, const char* title) {
	srand(time(NULL));

	if (!glfwInit())
		exit(EXIT_FAILURE);


	window = glfwCreateWindow(width, height, title, NULL, NULL);
	windowResolutionX = width;
	windowResolutionY = height;
	windowAspect = (float)width / (float)height;
	if (!window) {
		glfwTerminate();
		exit(EXIT_FAILURE);
	}

	glfwMakeContextCurrent(window);
	glfwSwapInterval(1);


	if (!gladLoadGL((GLADloadfunc)glfwGetProcAddress)) {
		printf("GLAD initialization failed\n");
		return -1;
	}

	printf("OpenGL Version: %s\n", glGetString(GL_VERSION));
	printf("Vendor %s\n", glGetString(GL_VENDOR));
	printf("Renderer %s\n", glGetString(GL_RENDERER));
	printf("GLSL %s\n", glGetString(GL_SHADING_LANGUAGE_VERSION));
	int major, minor, revision;
	glfwGetVersion(&major, &minor, &revision);
	printf("Using GLFW %i.%i.%i\n", major, minor, revision);


	glEnable(GL_ALPHA);
	glEnable(GL_DEPTH_TEST);
	glEnable(GL_STENCIL_TEST);
	glStencilOp(GL_KEEP, GL_KEEP, GL_REPLACE);

	return 0;
}

void Application::setupManagers() {
	modelManager.setupModels();
	shaderProgramManager.setupShaderPrograms();
	materialManager.setupMaterials();
	objectManager.setupObjects();
	sceneManager.setupScenes();

	attach(objectManager.getCamera("main"));
}


void Application::addKeyCallback(GLFWkeyfun callback) {
	glfwSetKeyCallback(window, callback);
}

GLFWwindow* Application::getWindow() {
	return window;
}


void Application::startFrame() {
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	//glClearColor(0.4f, 0.7f, 1.0f, 1.0f);
}

void Application::endFrame() {
	if (this->sceneManager.getActiveScene() != nullptr) {
		this->sceneManager.getActiveScene()->updateGameObjects();

		if (this->sceneManager.getActiveScene()->skybox != nullptr) {
			this->sceneManager.getActiveScene()->draw_skybox();
			glClear(GL_DEPTH_BUFFER_BIT);
		}
		this->sceneManager.getActiveScene()->draw();
	}

	glfwSwapBuffers(window);
	glfwPollEvents();
}


bool Application::running() {
	return !glfwWindowShouldClose(window);
}


float Application::getDeltaTime() const {
	return deltaTime;
}

void Application::updateDeltaTime() {
	const double currentTime = glfwGetTime();
	deltaTime = std::min(static_cast<float>(currentTime - lastFrameTime), maxDeltaTime);
	lastFrameTime = currentTime;
}

void Application::run() {
	lastFrameTime = glfwGetTime();
	while (this->running()) {
		this->updateDeltaTime();
		this->startFrame();

		auto* transform = objectManager.getCamera("main")->getTransform();
		glm::mat4 mat = transform->getMatrix();

		glm::vec3 forward = -glm::normalize(glm::vec3(mat[2]));
		forward.y = 0.0f;
		forward = glm::normalize(forward);
		glm::vec3 right   =  glm::normalize(glm::vec3(mat[0]));

		float actualForwardSpeed = forwardSpeed;
		float actualRightSpeed = rightSpeed;

		if (abs(forwardSpeed) > 0.0001f && abs(rightSpeed) > 0.0001f) {
			actualForwardSpeed /= static_cast<float>(sqrt(2));
			actualRightSpeed /= static_cast<float>(2);
		}


		transform->modifyTranslate(0, forward * actualForwardSpeed * deltaTime, true);
		transform->modifyTranslate(0, right * actualRightSpeed * deltaTime, true);


		this->endFrame();
	}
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
		sceneManager.setActiveScene("triangle");
	}

	if (key == GLFW_KEY_2 && action == GLFW_PRESS) {
		sceneManager.setActiveScene("triangle_switched");
	}

	if (key == GLFW_KEY_3 && action == GLFW_PRESS) {
		sceneManager.setActiveScene("solar_system");
	}

	if (key == GLFW_KEY_4 && action == GLFW_PRESS) {
		sceneManager.setActiveScene("clock_forest");
	}

	if (key == GLFW_KEY_5 && action == GLFW_PRESS) {
		sceneManager.setActiveScene("spheres");
	}

	if (key == GLFW_KEY_6 && action == GLFW_PRESS) {
		sceneManager.setActiveScene("eb408");
	}

	if (key == GLFW_KEY_7 && action == GLFW_PRESS) {
		sceneManager.setActiveScene("forest_day");
	}

	if (key == GLFW_KEY_8 && action == GLFW_PRESS) {
		sceneManager.setActiveScene("forest");
	}

	if (key == GLFW_KEY_9 && action == GLFW_PRESS) {
		sceneManager.setActiveScene("eb408");
	}

	if (key == GLFW_KEY_W && action == GLFW_PRESS) {
		forwardSpeed += cameraSpeed;
	}
	if (key == GLFW_KEY_S && action == GLFW_PRESS) {
		forwardSpeed -= cameraSpeed;
	}
	if (key == GLFW_KEY_D && action == GLFW_PRESS) {
		rightSpeed += cameraSpeed;
	}
	if (key == GLFW_KEY_A && action == GLFW_PRESS) {
		rightSpeed -= cameraSpeed;
	}

	if (key == GLFW_KEY_W && action == GLFW_RELEASE) {
		forwardSpeed -= cameraSpeed;
	}
	if (key == GLFW_KEY_S && action == GLFW_RELEASE) {
		forwardSpeed += cameraSpeed;
	}
	if (key == GLFW_KEY_D && action == GLFW_RELEASE) {
		rightSpeed -= cameraSpeed;
	}
	if (key == GLFW_KEY_A && action == GLFW_RELEASE) {
		rightSpeed += cameraSpeed;
	}

	if (key == GLFW_KEY_BACKSPACE && action == GLFW_PRESS) {
		if (selectedObject != nullptr) {
			sceneManager.getActiveScene()->removeObject(selectedObject);
			selectedObject = nullptr;
		}
	}
	if (key == GLFW_KEY_Z && action == GLFW_PRESS) {
		mode = "POINT_A";
	}
	if (key == GLFW_KEY_X && action == GLFW_PRESS) {
		mode = "POINT_B";
	}
	if (key == GLFW_KEY_P && action == GLFW_PRESS) {
		mode = "PLACE_STATIONARY";
	}
	if (key == GLFW_KEY_O && action == GLFW_PRESS) {
		mode = "PLACE_MOVING";
	}
	if (key == GLFW_KEY_I && action == GLFW_PRESS) {
		mode = "SELECT";
	}


	if (key == GLFW_KEY_F && action == GLFW_PRESS) {
		objectManager.getLight("flashlight")->enabled = !objectManager.getLight("flashlight")->enabled;
		objectManager.getLight("flashlight")->changed = true;
	}
	if (key == GLFW_KEY_G && action == GLFW_PRESS) {
		if (objectManager.getLight("flashlight")->enabled) {
			if (objectManager.getLight("flashlight")->intensity == 10.0f) {
				objectManager.getLight("flashlight")->intensity = 3.0f;
			} else {
				objectManager.getLight("flashlight")->intensity = 10.0f;
			}
			objectManager.getLight("flashlight")->changed = true;
		}
	}
}

void Application::mouseButtonCallback(GLFWwindow* window, int button, int action, int mods) {
	if (button == GLFW_MOUSE_BUTTON_LEFT && action == GLFW_PRESS) {
		leftMouseButtonDown = true;
		GLbyte color[4];
		GLfloat depth;
		GLuint index; // TODO: change to id, why is it index?

		GLint x = (GLint)lastCursorX;
		GLint y = (GLint)lastCursorY;

		int newy = windowResolutionY - y;

		glReadPixels(x, newy, 1, 1, GL_RGBA, GL_UNSIGNED_BYTE, color);
		glReadPixels(x, newy, 1, 1, GL_DEPTH_COMPONENT, GL_FLOAT, &depth);
		glReadPixels(x, newy, 1, 1, GL_STENCIL_INDEX, GL_UNSIGNED_INT, &index);

		printf("Clicked on pixel %d, %d, color %02hhx%02hhx%02hhx%02hhx, depth %f, stencil index %u\n", x, y, color[0], color[1], color[2], color[3], depth, index);

		if (index >= 200) {
			movedControlPoint = objectManager.getObject("controlPoint" + std::to_string(index - 200));
			//movedControlPoint->visible = false;
			return;
		}

		std::string name = "shrek" + std::to_string(index);

		if (mode == "SELECT") {
			if (index > 0) {
				selectedObject = objectManager.getObject(name);
				if (last != "") {
					if (last_index > 100) {
						objectManager.getObject(last)->setMaterial(materialManager.getMaterial("phong"));
					}
					else {
						objectManager.getObject(last)->setMaterial(materialManager.getMaterial("shrek"));
					}
					objectManager.getObject(last)->setCamera(objectManager.getCamera("main"));
				}
				objectManager.getObject(name)->setMaterial(materialManager.getMaterial("selected"));
				objectManager.getObject(name)->setCamera(objectManager.getCamera("main"));
				last = name;
				last_index = index;
			}
		}
		else {
			
			glm::vec3 screenX = glm::vec3(x, newy, depth);
			glm::mat4 view = sceneManager.getActiveScene()->getActiveCamera()->getViewMatrix();
			glm::mat4 projection = sceneManager.getActiveScene()->getActiveCamera()->getProjectionMatrix();
			glm::vec4 viewPort = glm::vec4(0, 0, windowResolutionX, windowResolutionY);
			glm::vec3 pos = glm::unProject(screenX, view, projection, viewPort);

			printf("unProject [%f,%f,%f]\n", pos.x, pos.y, pos.z);
			if (mode == "PLACE_STATIONARY") {
				name = "shrek" + std::to_string(test);
				printf("Adding new shrek with id %d\n", test);

				//TODO: ids should be recycled
				DrawableObject* shrek = objectManager.addObject(name.c_str(), std::make_unique<DrawableObject>(modelManager.getModel("shrek"), materialManager.getMaterial("shrek"), test));
				shrek->setTransform(new Translate(glm::vec3(pos.x, pos.y, pos.z)));
				sceneManager.getActiveScene()->addObject(shrek);
				sceneManager.getActiveScene()->setupLights();
				test++;
			}
			if (mode == "PLACE_MOVING") {
				name = "shrek" + std::to_string(test + 100);
				printf("Adding new moving superman with id %d\n", test);
				DrawableObject* movingSuperman = objectManager.addObject(name.c_str(), std::make_unique<MovingSuperman>(modelManager.getModel("superman"), materialManager.getMaterial("phong"), pointA, pointB, test + 100));
				sceneManager.getActiveScene()->addObject(movingSuperman);
				sceneManager.getActiveScene()->setupLights();
				test++;
			}
			else if (mode == "POINT_A") {
				pointA = pos;
			}
			else if (mode == "POINT_B") {
				pointB = pos;
			}
		}
	}
	else if (button == GLFW_MOUSE_BUTTON_LEFT && action == GLFW_RELEASE) {
		leftMouseButtonDown = false;
	}

	else if (button == GLFW_MOUSE_BUTTON_RIGHT && action == GLFW_PRESS) {
		rightMouseButtonDown = true;
	}
	else if (button == GLFW_MOUSE_BUTTON_RIGHT && action == GLFW_RELEASE) {
		rightMouseButtonDown = false;
	}
}

void Application::cursorPositionCallback(GLFWwindow* window, double xpos, double ypos) {
	const float offsetX = lastCursorX - xpos;
	const float offsetY = lastCursorY - ypos;

	if (rightMouseButtonDown) {
		auto* camera = objectManager.getCamera("main");
		const glm::vec2 currentRotation = camera->getRotation();

		const float newPitch = std::clamp(currentRotation.x + offsetY * 0.1f, -89.0f, 89.0f);

		float newYaw = std::fmod(currentRotation.y + offsetX * 0.1f, 360.0f);
		if (newYaw < 0.0f) {
			newYaw += 360.0f;
		}

		camera->getTransform()->modifyRotate(1, newYaw, false);
		camera->getTransform()->modifyRotate(2, newPitch, false);
	}

	if (leftMouseButtonDown && movedControlPoint != nullptr) {
		const auto* camera = objectManager.getCamera("main");
		const glm::mat4 view = camera->getViewMatrix();

		const glm::vec3 right = glm::vec3(view[0][0], view[1][0], view[2][0]); // TODO: understand
		const glm::vec3 up    = glm::vec3(view[0][1], view[1][1], view[2][1]);

		const glm::vec3 pointPosition = movedControlPoint->getTransform()->getPosition();
		const float distance = glm::length(pointPosition - camera->getPosition());
		const float unitsPerPixel = 2.0f * distance * std::tan(glm::radians(60.0f) / 2.0f) / windowResolutionY;

		const glm::vec3 delta = (-offsetX * right + offsetY * up) * unitsPerPixel;

		movedControlPoint->getTransform()->modifyTranslate(0, delta, true);
	}

	lastCursorX = xpos;
	lastCursorY = ypos;
}


void Application::windowResizeCallback(GLFWwindow* window, int width, int height) {
	if (width == 0 || height == 0) return;

	glViewport(0, 0, width, height);
	windowResolutionX = width;
	windowResolutionY = height;
	windowAspect = (float)width / (float)height;
	notify();
}