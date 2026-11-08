// This file was created by Pavel Brazda - BRA0241

#include "TransformComposite.h"

TransformComponent* TransformComposite::add(std::unique_ptr<TransformComponent> transform) {
    transformations.push_back(std::move(transform));
    return transformations.back().get();
}

glm::mat4 TransformComposite::getMatrix() {
    glm::mat4 result = glm::mat4(1.0f);
    for (const std::unique_ptr<TransformComponent>& t : transformations) {
        result = result * t->getMatrix();
    }
    return result;
}
