// This file was created by Pavel Brazda - BRA0241

#ifndef CAMERA_H
#define CAMERA_H

#include "includer.h"
#include "Helpers/Observer.h"
#include "SceneObject.h"
#include "Helpers/Subject.h"

class Camera: public Observer, public Subject, public SceneObject {
public:
	glm::mat4 getViewMatrix() const;
	glm::mat4 getProjectionMatrix() const;
	glm::vec3 getPosition() const;
	glm::vec2 getRotation() const;

	void updateObserver() override;
	float fov = 60.0f;
private:
	glm::vec3 up = glm::vec3(0.0f, 1.0f, 0.0f);
};

#endif