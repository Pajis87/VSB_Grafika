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

/*
glm::vec3 Camera::getRotation() const {
	float rotX = glm::degrees(acos(target.y));
	float rotY = glm::degrees(atan2(-target.z, target.x));

	if (rotY < 0.0f) {
		rotY += 360.0f;
	}
	return glm::vec3(rotX, rotY, 0.0f);
}



void Camera::setRotation(glm::vec3 rotation) {
	rotation.x = std::clamp(rotation.x, 10.0f, 170.0f);

	target.x = sin(glm::radians(rotation.x)) * cos(glm::radians(rotation.y));
	target.y = cos(glm::radians(rotation.x));
	target.z = -sin(glm::radians(rotation.x)) * sin(glm::radians(rotation.y));
	notify();
}


void Camera::moveForward(glm::vec3 offset) {
	glm::vec3 front = glm::vec3(target.x, 0.0f, target.z);
	glm::vec3 right = glm::cross(front, glm::vec3(0.0f, 1.0f, 0.0f));

	glm::vec3 newPosition = getPosition() + (front * offset.z) + (right * offset.x);

	setPosition(newPosition);
}

void Camera::addRotationOffset(glm::vec3 offset) {
	setRotation(getRotation() + offset);
}
*/

void Camera::updateObserver() {
	notify();
}