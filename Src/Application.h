// This file was created by Pavel Brazda - BRA0241

#ifndef EASY_GL_H
#define EASY_GL_H

#include "Scene.h"
#include "Helpers/Subject.h"
#include "Managers/SceneManager.h"
#include "Managers/ObjectManager.h"
#include "Managers/ModelManager.h"
#include "Managers/ShaderProgramManager.h"
#include "Managers/MaterialManager.h"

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

	float getDeltaTime() const;

	float windowAspect = 1.0f;
private:
	void updateDeltaTime();

	float deltaTime = 0.0f;   // seconds since the previous frame
	double lastFrameTime = 0.0;
	static constexpr float maxDeltaTime = 0.1f; // prevents huge jumps after stalls (window drag, breakpoint)
	float cameraSpeed = 4.8f; // units per second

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
	TextureManager textureManager;
	MaterialManager materialManager;
};

#endif