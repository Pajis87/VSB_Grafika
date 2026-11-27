// This file was created by Pavel Brazda - BRA0241

#ifndef CUBIC_BEZIER_CURVE_H
#define CUBIC_BEZIER_CURVE_H

#include "Curve.h"

class CubicBezierCurve : public Curve {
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
public:
    CubicBezierCurve();

    glm::vec3 getByIndex(int index) const;
    void setByIndex(int index, glm::vec3 point);

    glm::vec3 getA() const;
    glm::vec3 getB() const;
    glm::vec3 getC() const;
    glm::vec3 getD() const;

    void setA(glm::vec3 point);
    void setB(glm::vec3 point);
    void setC(glm::vec3 point);
    void setD(glm::vec3 point);

    float getSpeed(float t) const;
    glm::vec3 getDirection(float t) const;
};

#endif
