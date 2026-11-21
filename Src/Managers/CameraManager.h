// This file was created by Pavel Brazda - BRA0241

#ifndef CAMERA_MANAGER_H
#define CAMERA_MANAGER_H

#include "../gl_includer.h"
#include "Camera.h"

class CameraManager {
public:
	Camera* getCamera(const std::string& name);
	Camera* addCamera(const std::string& name, std::unique_ptr<Camera> camera);

	void setupCameras();
private:
	std::map<std::string, std::unique_ptr<Camera>> cameras;
};

#endif