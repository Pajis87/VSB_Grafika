// This file was created by Pavel Brazda - BRA0241

#include "CubicBezierCurve.h"

glm::vec3 CubicBezierCurve::returnDerivative(const float t) const {
    const auto dParameters = glm::vec4(3.0f * t * t, 2.0f * t, 1.0f, 0.0f);
    return dParameters * basePolynomials * glm::transpose(pointsMatrix);
}

void CubicBezierCurve::updateObserver() {
    buildPointsMatrix();
}

float CubicBezierCurve::getSpeed(const float t) {
    return glm::length(returnDerivative(t));
}

glm::vec3 CubicBezierCurve::getDirection(const float t) {
    return glm::normalize(returnDerivative(t));
}

void CubicBezierCurve::buildPointsMatrix() {
    for (int i = 0; i < 4; i++) {
        pointsMatrix[i] = pointTransforms.at(i)->getPosition();
    }
}

CubicBezierCurve::CubicBezierCurve(std::vector<TransformComponent*> pointTransforms) { // TODO: might be better to just have 4 parameters, maybe not, since it acts as SplineCurve now
    if (pointTransforms.size() != 4) {
        throw std::invalid_argument("Cubic bezier curve has to be constructed from 4 points");
    }
    for (int i = 0; i < 4; i++) {
        pointTransforms.at(i)->attach(this);
        this->pointTransforms.push_back(pointTransforms.at(i));
    }
    buildPointsMatrix();
}

glm::vec3 CubicBezierCurve::returnValue(const float t) {
    const auto parameters = glm::vec4(t * t * t, t * t, t, 1.0f);
    return parameters * basePolynomials * glm::transpose(pointsMatrix);
}

TransformComponent* CubicBezierCurve::getByIndex(const int index) const {
    if (index < 0 || index >= 4) {
        throw std::invalid_argument("Index can only be range 0-3.");
    }
    return pointTransforms[index];
}

void CubicBezierCurve::setByIndex(const int index, TransformComponent* pointTransform) {
    if (index < 0 || index >= 4) {
        throw std::invalid_argument("Index can only be range 0-3.");
    }
    pointTransforms[index] = pointTransform; // TODO: remove and add observer
    buildPointsMatrix();
}
