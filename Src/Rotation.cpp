// This file was created by Pavel Brazda - BRA0241

#include "Rotate.h"

Rotate::Rotate(float angle, const glm::vec3& axis) {
    this->angleDegrees = angle;
    this->axis = axis;
}

void Rotate::setAngle(float angle) {
    angleDegrees = angle;
}

glm::mat4 Rotate::getMatrix() {
    return glm::rotate(glm::mat4(1.0f), glm::radians(angleDegrees), axis);
}
