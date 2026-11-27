// This file was created by Pavel Brazda - BRA0241

#include "CubicBezierCurve.h"

glm::vec3 CubicBezierCurve::returnDerivative(const float t) const {
    const auto dParameters = glm::vec4(3.0f * t * t, 2.0f * t, 1.0f, 0.0f);
    return dParameters * basePolynomials * glm::transpose(pointsMatrix);
}

float CubicBezierCurve::getSpeed(const float t) const {
    return glm::length(returnDerivative(t));
}

glm::vec3 CubicBezierCurve::getDirection(const float t) const {
    return glm::normalize(returnDerivative(t));
}

void CubicBezierCurve::buildPointsMatrix() {
    for (int i = 0; i < 4; i++) {
        pointsMatrix[i] = points.at(i);
    }
}

CubicBezierCurve::CubicBezierCurve(): Curve(4) {
    for (int i = 0; i < 4; i++) {
        points.push_back(glm::vec3(0));
    }
}

glm::vec3 CubicBezierCurve::returnValue(const float t) {
    const auto parameters = glm::vec4(t * t * t, t * t, t, 1.0f);
    return parameters * basePolynomials * glm::transpose(pointsMatrix);
}

glm::vec3 CubicBezierCurve::getByIndex(const int index) const {
    if (index < 0 || index >= 4) {
        throw std::invalid_argument("Index can only be range 0-3.");
    }
    return points[index];
}

void CubicBezierCurve::setByIndex(const int index, glm::vec3 point) {
    if (index < 0 || index >= 4) {
        throw std::invalid_argument("Index can only be range 0-3.");
    }
    points[index] = point;
    buildPointsMatrix();
}

glm::vec3 CubicBezierCurve::getA() const {
    return points.at(0);
}
glm::vec3 CubicBezierCurve::getB() const {
    return points.at(1);
}
glm::vec3 CubicBezierCurve::getC() const {
    return points.at(2);
}
glm::vec3 CubicBezierCurve::getD() const {
    return points.at(3);
}

void CubicBezierCurve::setA(const glm::vec3 point) {
    points.at(0) = point;
    buildPointsMatrix();
}
void CubicBezierCurve::setB(const glm::vec3 point) {
    points.at(1) = point;
    buildPointsMatrix();
}
void CubicBezierCurve::setC(const glm::vec3 point) {
    points.at(2) = point;
    buildPointsMatrix();
}
void CubicBezierCurve::setD(const glm::vec3 point) {
    points.at(3) = point;
    buildPointsMatrix();
}

