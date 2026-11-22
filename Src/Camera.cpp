// This file was created by Pavel Brazda - BRA0241

#include "Camera.h"
#include "Application.h"


glm::mat4 Camera::getViewMatrix() const {
	const glm::vec3 target = -glm::normalize(glm::vec3(transform->getMatrix()[2]));
	const glm::vec3 position = getPosition();
	return glm::lookAt(position, position + target, up);
}

glm::mat4 Camera::getProjectionMatrix() const {
	return glm::perspective(glm::radians(fov), Application::getInstance()->windowAspect, 0.1f, 100.0f);
}


glm::vec3 Camera::getPosition() const {
	return glm::vec3(transform->getMatrix()[3]);
}

glm::vec2 Camera::getRotation() const {
	const glm::vec3 back = glm::normalize(glm::vec3(transform->getMatrix()[2]));

	const float pitch = std::asin(std::clamp(-back.y, -1.0f, 1.0f));
	const float yaw = std::atan2(back.x, back.z);

	return glm::degrees(glm::vec2(pitch, yaw));
}


void Camera::updateObserver() {
	notify();
}