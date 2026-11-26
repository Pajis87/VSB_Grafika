// This file was created by Pavel Brazda - BRA0241

#ifndef CURVE_H
#define CURVE_H

#include "../includer.h"


class Curve {
protected:
    int pointCount;
    std::vector<glm::vec3> points = std::vector<glm::vec3>();
    virtual glm::vec3 returnValue(float t) = 0;
public:
    Curve(int pointCount);
    virtual ~Curve() = default;

    glm::vec3 getValue(float t);

    void bruh();
};

#endif