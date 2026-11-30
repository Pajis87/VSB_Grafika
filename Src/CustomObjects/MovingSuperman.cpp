// This file was created by Pavel Brazda - BRA0241

#include "MovingSuperman.h"
#include "../Application.h"
#include "../Helpers/Transforms/TransformComposite.h"

MovingSuperman::MovingSuperman(Model* model, Material* material, glm::vec3 pointA, glm::vec3 pointB, int id) : DrawableObject(model, material, id), pointA(pointA), pointB(pointB) {
	this->currentPos = pointA;
	this->pointA = pointA;
	this->pointB = pointB;
	this->direction = glm::normalize(pointB - pointA);

	float yaw = glm::degrees(std::atan2(-direction.x, -direction.z));
	float pitch = glm::degrees(std::asin(glm::clamp(direction.y, -1.0f, 1.0f)));

    auto* transform = new TransformComposite();
	translate = new Translate(currentPos);

	yawRotate = new Rotate(yaw, glm::vec3(0.0f, 1.0f, 0.0f));
	pitchRotate = new Rotate(pitch, glm::vec3(1.0f, 0.0f, 0.0f));

    transform->add(translate);
    transform->add(yawRotate);
    transform->add(pitchRotate);
    transform->add(new Rotate(180.0f, glm::vec3(0.0f, 1.0f, 0.0f)));

    setTransform(transform);
}

void MovingSuperman::update() {
    bool turned = false;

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
        yawRotate->modifyRotate(yaw, false);
        pitchRotate->modifyRotate(pitch, false);
    }

    // Never step past the target, otherwise with a larger deltaTime the 0.01 arrival check could be skipped
    const float speed = 1.2f; // units per second
    const glm::vec3 target = glm::dot(direction, pointB - pointA) > 0.0f ? pointB : pointA;
    const float step = std::min(speed * Application::getInstance()->getDeltaTime(), glm::distance(currentPos, target));
    currentPos += direction * step;
    translate->modifyTranslate(currentPos, false);
}