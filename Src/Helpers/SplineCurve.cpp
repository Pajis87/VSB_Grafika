// This file was created by Pavel Brazda - BRA0241

#include "SplineCurve.h"

SplineCurve::SplineCurve(const int segmentCount, std::vector<TransformComponent*> pointTransforms) {
     this->segmentCount = segmentCount;
     if (pointTransforms.size() != segmentCount * 3 + 1) {
          throw std::invalid_argument("Spline curve has to be constructed from 3k+1 points"); // TODO: edit all exception to include called
     }
     for (int i = 0; i < pointTransforms.size(); i++) {
          pointTransforms.at(i)->attach(this);
          this->pointTransforms.push_back(pointTransforms.at(i));
     }
     for (int i = 0; i < segmentCount; i++) {
          pointsMatrices.push_back(glm::mat4x3(1.0f));
          buildPointsMatrix(i);
     }
}

glm::vec3 SplineCurve::returnValue(float t) {
     const int index = std::min(static_cast<int>(std::floor(t)), segmentCount - 1);
     t -= index;
     const auto parameters = glm::vec4(t * t * t, t * t, t, 1.0f);
     return parameters * basePolynomials * glm::transpose(pointsMatrices[index]);
}

glm::vec3 SplineCurve::returnDerivative(float t) const {
     const int index = std::min(static_cast<int>(std::floor(t)), segmentCount - 1);
     t -= index;
     const auto dParameters = glm::vec4(3.0f * t * t, 2.0f * t, 1.0f, 0.0f);
     return dParameters * basePolynomials * glm::transpose(pointsMatrices[index]);
}

void SplineCurve::buildPointsMatrix(const int index) {
     for (int i = 0; i < 4; i++) {
          pointsMatrices[index][i] = pointTransforms.at(3 * index + i)->getPosition();
     }
}

float SplineCurve::getSpeed(const float t) {
     return glm::length(returnDerivative(t));
}

glm::vec3 SplineCurve::getDirection(const float t) {
     return glm::normalize(returnDerivative(t));
}

glm::vec3 SplineCurve::getValue(const float t) {
     if (t < 0.0f) {
          throw std::invalid_argument("Curve value must be larger than 0");
     }
     if (t > static_cast<float>(segmentCount)) {
          throw std::invalid_argument("Spline curve value must be smaller than segment count");
     }

     return returnValue(t);
}
