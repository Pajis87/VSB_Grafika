// This file was created by Pavel Brazda - BRA0241

#include "Translate.h"

Translate::Translate(const glm::vec3& offset) {
    this->translation = offset;
}

glm::mat4 Translate::getMatrix() {
    return glm::translate(glm::mat4(1.0f), translation);
}

void Translate::modifyTranslate(const glm::vec3 translation, const bool offset) {
    if (offset) {
        this->translation += translation;
    } else {
        this->translation = translation;
    }
    this->notify();
}
