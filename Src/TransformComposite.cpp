// This file was created by Pavel Brazda - BRA0241

#include "TransformComposite.h"

#include "Rotate.h"
#include "Scale.h"
#include "Translate.h"

TransformComponent* TransformComposite::add(TransformComponent* transform) {
    transformations.push_back(transform);
    return transformations.back();
}

glm::mat4 TransformComposite::getMatrix() {
    auto result = glm::mat4(1.0f);
    for (TransformComponent* t : transformations) {
        result = result * t->getMatrix();
    }
    return result;
}

void TransformComposite::modifyTranslate(const int index, const glm::vec3 translation, const bool offset) {
    if (index > transformations.size() - 1) {
        throw std::invalid_argument("Index out of range. Called modifyTranslate with index greater than transformations size.");
    }

    auto* translate = dynamic_cast<Translate*>(transformations[index]);
    if (translate == nullptr) {
        throw std::invalid_argument("Invalid transformation type. Called modifyTranslate on non translation transformation.");
    }
    translate->modifyTranslate(translation, offset);
    this->notify();
}

void TransformComposite::modifyRotate(const int index, const float angle, const bool offset) {
    if (index > transformations.size() - 1) {
        throw std::invalid_argument("Index out of range. Called modifyRotate with index greater than transformations size.");
    }

    auto* rotate = dynamic_cast<Rotate*>(transformations[index]);
    if (rotate == nullptr) {
        throw std::invalid_argument("Invalid transformation type. Called modifyRotate on non rotate transformation.");
    }
    rotate->modifyRotate(angle, offset);
    this->notify();
}

void TransformComposite::modifyScale(const int index, const glm::vec3 factors, const bool offset) {
    if (index > transformations.size() - 1) {
        throw std::invalid_argument("Index out of range. Called modifyScale with index greater than transformations size.");
    }

    auto* scale = dynamic_cast<Scale*>(transformations[index]);
    if (scale == nullptr) {
        throw std::invalid_argument("Invalid transformation type. Called modifyScale on non scale transformation.");
    }
    scale->modifyScale(factors, offset);
    this->notify();
}

TransformComposite * TransformComposite::getComposite(int index) {
    if (index > transformations.size() - 1) {
        throw std::invalid_argument("Index out of range. Called getComposite with index greater than transformations size.");
    }

    auto* scale = dynamic_cast<TransformComposite*>(transformations[index]);
    if (scale == nullptr) {
        throw std::invalid_argument("Invalid transformation type. Called getComposite on non composite transformation.");
    }
    return scale;
}
