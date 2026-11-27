// This file was created by Pavel Brazda - BRA0241

#include "Rotate.h"

Rotate::Rotate(const float angle, const glm::vec3& axis) {
    this->angleDegrees = angle;
    this->axis = axis;
}

glm::mat4 Rotate::getMatrix() {
    return glm::rotate(glm::mat4(1.0f), glm::radians(angleDegrees), axis);
}

void Rotate::modifyRotate(const float angle, const bool offset) {
    if (offset) {
        angleDegrees += angle;
    } else {
        angleDegrees = angle;
    }
    this->notify();
}
