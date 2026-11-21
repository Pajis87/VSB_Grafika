// This file was created by Pavel Brazda - BRA0241

#ifndef EASY_GL_H
#define EASY_GL_H

#include "../Scene.h"
#include "../Subject.h"
#include "Managers/SceneManager.h"
#include "ObjectManager.h"
#include "Managers/ModelManager.h"
#include "Managers/ShaderProgramManager.h"
#include "Managers/MaterialManager.h"
#include "Managers/CameraManager.h"

class Application: public Subject {
public:
	static Application* getInstance();

	int init(int width, int height, const char* title);
	void addKeyCallback(GLFWkeyfun callback);
	GLFWwindow* getWindow();
	void startFrame();
	void endFrame();
	bool running();
	void run();
	void setupCallbacks();

	void keyCallback(GLFWwindow* window, int key, int scancode, int action, int mods);
	void mouseButtonCallback(GLFWwindow* window, int button, int action, int mods);
	void cursorPositionCallback(GLFWwindow* window, double xpos, double ypos);
	void windowResizeCallback(GLFWwindow* window, int width, int height);

	void setupManagers();

	float windowAspect = 1.0f;
private:
	Application();
	static Application* instance;
	GLFWwindow* window;

	int windowResolutionX;
	int windowResolutionY;

	bool leftMouseButtonDown = false;
	bool rightMouseButtonDown = false;
	float forwardSpeed = 0.0f;
	float rightSpeed = 0.0f;

	float lastCursorX = -1.0f;
	float lastCursorY = -1.0f;

	SceneManager sceneManager;
	ObjectManager objectManager;
	ModelManager modelManager;
	ShaderProgramManager shaderProgramManager;
	MaterialManager materialManager;
	CameraManager cameraManager;
};

#endif