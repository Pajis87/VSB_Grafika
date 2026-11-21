// This file was created by Pavel Brazda - BRA0241

#include "CameraManager.h"


Camera* CameraManager::getCamera(const std::string& name) {
	auto it = cameras.find(name);
	if (it != cameras.end()) {
		return it->second.get();
	}
	throw std::invalid_argument("Trying to reference Camera that does not exist. Called getCamera with invalid name.");
}

Camera* CameraManager::addCamera(const std::string& name, std::unique_ptr<Camera> camera) {
	this->cameras[name] = std::move(camera);
	return this->cameras[name].get();
}


void CameraManager::setupCameras() {
	addCamera("main", std::make_unique<Camera>());
}