// This file was created by Pavel Brazda - BRA0241

#ifndef EASY_GL_H
#define EASY_GL_H

#include <map>

#include "Scene.h"

class Application {
public:
	static Application* getInstance();

	int init(int width, int height, const char* title);
	void addKeyCallback(GLFWkeyfun callback);
	GLFWwindow* getWindow();
	void setActiveScene(Scene* scene);
	void startFrame();
	void endFrame();
	bool running();
	void run();


	void createScenes();
	void setupCameras();
	void setupShaders();
	void setupModels();
	void setupDrawableObjects();
	void setupScenes();
	void setupCallbacks();

	void keyCallback(GLFWwindow* window, int key, int scancode, int action, int mods);
	void mouseButtonCallback(GLFWwindow* window, int button, int action, int mods);
	void cursorPositionCallback(GLFWwindow* window, double xpos, double ypos);
	void windowResizeCallback(GLFWwindow* window, int width, int height);

	void subscribe(Listener* subscriber);
	void notifySubscribers();

	float windowAspect = 1.0f;
private:
	Application();
	static Application* instance;
	GLFWwindow* window;
	Scene* activeScene;

	std::map<std::string, Scene*> scenes;
	std::map<std::string, ShaderProgram*> shaderPrograms;
	std::map<std::string, DrawableObject*> drawableObjects;
	std::map<std::string, Model*> models;
	std::map<std::string, Camera*> cameras;

	std::vector<Listener*> subscribers = std::vector<Listener*>();

	bool rightMouseButtonDown = false;
	float forwardSpeed = 0.0f;
	float rightSpeed = 0.0f;

	float lastCursorX = -1.0f;
	float lastCursorY = -1.0f;

};

#endif