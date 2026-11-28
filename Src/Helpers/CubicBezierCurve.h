// This file was created by Pavel Brazda - BRA0241

#ifndef CUBIC_BEZIER_CURVE_H
#define CUBIC_BEZIER_CURVE_H

#include "Curve.h"

class CubicBezierCurve : public Curve, public Observer {
protected:
    glm::mat4 basePolynomials = glm::mat4(
        glm::vec4(-1.0f,  3.0f, -3.0f, 1.0f),
        glm::vec4( 3.0f, -6.0f,  3.0f, 0.0f),
        glm::vec4(-3.0f,  3.0f,  0.0f, 0.0f),
        glm::vec4( 1.0f,  0.0f,  0.0f, 0.0f)
    );
    glm::mat4x3 pointsMatrix = glm::mat4x3(1.0f); // TODO: is public or protected first? Sort methods in cpp file and here

    glm::vec3 returnValue(float t) override;
    void buildPointsMatrix();
    glm::vec3 returnDerivative(float t) const;
    void updateObserver() override;
public:
    CubicBezierCurve(std::vector<TransformComponent*> pointTransforms);

    TransformComponent* getByIndex(int index) const;
    void setByIndex(int index, TransformComponent* pointTransform);

    float getSpeed(float t) override;
    glm::vec3 getDirection(float t) override;
};

#endif
