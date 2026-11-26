// This file was created by Pavel Brazda - BRA0241

#include "Curve.h"


Curve::Curve(const int pointCount) {
    this->pointCount = pointCount;
}

glm::vec3 Curve::getValue(const float t) {
    if (t < 0.0f) {
      throw std::invalid_argument("Curve value must be larger than 0");
    }
    if (t > 1.0f) {
      throw std::invalid_argument("Curve value must be smaller than 1");
    }

    return returnValue(t);
}
