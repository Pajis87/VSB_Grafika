// This file was created by Pavel Brazda - BRA0241

#include "TransformComposite.h"

TransformComponent* TransformComposite::add(TransformComponent* transform) {
    transformations.push_back(transform);
    return transformations.back();
}

glm::mat4 TransformComposite::getMatrix() {
    glm::mat4 result = glm::mat4(1.0f);
    for (TransformComponent* t : transformations) {
        result = result * t->getMatrix();
    }
    return result;
}
