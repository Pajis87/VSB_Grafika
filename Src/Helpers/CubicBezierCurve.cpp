// This file was created by Pavel Brazda - BRA0241

#include "CubicBezierCurve.h"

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
    const auto A = glm::mat4(
        glm::vec4(-1.0, 3.0, -3.0, 1.0),
        glm::vec4(3.0, -6.0, 3.0, 0),
        glm::vec4(-3.0, 3.0, 0, 0),
        glm::vec4(1, 0, 0, 0)
    );

    const auto parameters = glm::vec4(t * t * t, t * t, t, 1.0f);
    return parameters * A * glm::transpose(pointsMatrix);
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

