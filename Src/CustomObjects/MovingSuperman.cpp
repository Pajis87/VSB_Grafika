// This file was created by Pavel Brazda - BRA0241

#include "MovingSuperman.h"

MovingSuperman::MovingSuperman(Model* model, Material* material, glm::vec3 pointA, glm::vec3 pointB, int id) : DrawableObject(model, material, id), pointA(pointA), pointB(pointB) {
	/*this->currentPos = pointA;
	this->pointA = pointA;
	this->pointB = pointB;
	this->direction = glm::normalize(pointB - pointA);

	float yaw = glm::degrees(std::atan2(-direction.x, -direction.z));
	float pitch = glm::degrees(std::asin(glm::clamp(direction.y, -1.0f, 1.0f)));

	translate = static_cast<Translate*>(getTransform().add(std::make_unique<Translate>(currentPos)));

	yawRotate = static_cast<Rotate*>(getTransform().add(std::make_unique<Rotate>(yaw, glm::vec3(0.0f, 1.0f, 0.0f))));
	pitchRotate = static_cast<Rotate*>(getTransform().add(std::make_unique<Rotate>(pitch, glm::vec3(1.0f, 0.0f, 0.0f))));

	getTransform().add(std::make_unique<Rotate>(180.0f, glm::vec3(0.0f, 1.0f, 0.0f)));*/
}

void MovingSuperman::update() {
    /*bool turned = false;

    if (glm::distance(currentPos, pointB) < 0.01f) {
        direction = glm::normalize(pointA - pointB);
        turned = true;
    }
    else if (glm::distance(currentPos, pointA) < 0.01f) {
        direction = glm::normalize(pointB - pointA);
        turned = true;
    }

    if (turned) {
        float yaw = glm::degrees(std::atan2(-direction.x, -direction.z));
        float pitch = glm::degrees(std::asin(glm::clamp(direction.y, -1.0f, 1.0f)));
        yawRotate->setAngle(yaw);
        pitchRotate->setAngle(pitch);
    }

    currentPos += direction * 0.02f;
    translate->setTranslation(currentPos);*/
}