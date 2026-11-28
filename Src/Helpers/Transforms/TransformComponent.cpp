// This file was created by Pavel Brazda - BRA0241


#include "TransformComponent.h"


void TransformComponent::modifyTranslate(glm::vec3 translation, bool offset) {
    throw std::invalid_argument("Invalid transformation type. Called modifyTranslate without index on composite type.");
}
void TransformComponent::modifyRotate(float angle, bool offset) {
    throw std::invalid_argument("Invalid transformation type. Called modifyRotate without index on composite type.");
}
void TransformComponent::modifyScale(glm::vec3 factors, bool offset) {
    throw std::invalid_argument("Invalid transformation type. Called modifyScale without index on composite type.");
}

void TransformComponent::modifyTranslate(int index, glm::vec3 translation, bool offset) {
    throw std::invalid_argument("Invalid transformation type. Called modifyTranslate with index on non composite type.");
}
void TransformComponent::modifyRotate(int index, float angle, bool offset) {
    throw std::invalid_argument("Invalid transformation type. Called modifyRotate with index on non composite type.");
}
void TransformComponent::modifyScale(int index, glm::vec3 factors, bool offset) {
    throw std::invalid_argument("Invalid transformation type. Called modifyScale with index on non composite type.");
}

TransformComposite* TransformComponent::getComposite(int index) {
    throw std::invalid_argument("Invalid transformation type. Called getComposite on non composite type.");
}

glm::vec3 TransformComponent::getPosition() {
    return glm::vec3(getMatrix()[3]);
}
