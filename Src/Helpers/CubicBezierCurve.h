// This file was created by Pavel Brazda - BRA0241

#ifndef CUBIC_BEZIER_CURVE_H
#define CUBIC_BEZIER_CURVE_H

#include "Curve.h"

class CubicBezierCurve : public Curve {
protected:
    glm::mat4x3 pointsMatrix = glm::mat4x3(1.0f);
    glm::vec3 returnValue(float t) override;
    void buildPointsMatrix();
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
};

#endif
