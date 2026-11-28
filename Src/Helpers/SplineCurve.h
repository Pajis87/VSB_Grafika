// This file was created by Pavel Brazda - BRA0241

#ifndef SPLINE_CURVE_H
#define SPLINE_CURVE_H

#include "Curve.h"
#include "TransformComponent.h"
#include "../includer.h"


class SplineCurve: public Curve, Observer {
protected:
    int segmentCount;
    glm::mat4 basePolynomials = glm::mat4(
        glm::vec4(-1.0f,  3.0f, -3.0f, 1.0f),
        glm::vec4( 3.0f, -6.0f,  3.0f, 0.0f),
        glm::vec4(-3.0f,  3.0f,  0.0f, 0.0f),
        glm::vec4( 1.0f,  0.0f,  0.0f, 0.0f)
    );
    std::vector<glm::mat4x3> pointsMatrices = std::vector<glm::mat4x3>();
    std::vector<TransformComponent*> pointTransforms = std::vector<TransformComponent*>();
    glm::vec3 returnValue(float t) override;
    glm::vec3 returnDerivative(float t) const;
    void buildPointsMatrix(int index);
public:
    SplineCurve(int segmentCount, std::vector<TransformComponent*> pointTransforms);
    glm::vec3 getValue(float t) override;

    float getSpeed(float t) override;
    glm::vec3 getDirection(float t) override;

    int getSegmentCount();
};

inline int SplineCurve::getSegmentCount() {
    return segmentCount;
}

#endif
