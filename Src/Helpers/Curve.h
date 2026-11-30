// This file was created by Pavel Brazda - BRA0241

#ifndef CURVE_H
#define CURVE_H

#include "Transforms/TransformComponent.h"
#include "../includer.h"


class Curve {
protected:
    std::vector<TransformComponent*> pointTransforms = std::vector<TransformComponent*>();
    virtual glm::vec3 returnValue(float t) = 0;
public:
    virtual ~Curve() = default;

    virtual glm::vec3 getValue(float t);
    virtual float getSpeed(float t) = 0;
    virtual glm::vec3 getDirection(float t) = 0;
};

#endif