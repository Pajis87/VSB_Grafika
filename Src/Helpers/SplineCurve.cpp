// This file was created by Pavel Brazda - BRA0241

#include "SplineCurve.h"

SplineCurve::SplineCurve(const int segmentCount, std::vector<TransformComponent*> pointTransforms, const Continuity continuity) {
     this->segmentCount = segmentCount;
     this->continuity = continuity;
     if (pointTransforms.size() != segmentCount * 3 + 1) {
          throw std::invalid_argument("Spline curve has to be constructed from 3k+1 points");
     }
     for (int i = 0; i < pointTransforms.size(); i++) {
          pointTransforms.at(i)->attach(this);
          this->pointTransforms.push_back(pointTransforms.at(i));
     }
     for (int i = 0; i < segmentCount; i++) {
          pointsMatrices.push_back(glm::mat4x3(1.0f));
     }
     enforceContinuity();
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

glm::vec3 SplineCurve::getConstrainedPoint(const int pointIndex) const {
     const glm::vec3 point = pointTransforms.at(pointIndex)->getPosition();

     if (continuity == Continuity::C0 || pointIndex < 4 || pointIndex % 3 != 1) {
          return point;
     }

     const glm::vec3 joint = pointTransforms.at(pointIndex - 1)->getPosition();
     const glm::vec3 previous = pointTransforms.at(pointIndex - 2)->getPosition();
     const glm::vec3 incoming = joint - previous;

     if (continuity == Continuity::C1) {
          return joint + incoming;
     }

     const float incomingLength = glm::length(incoming);
     if (incomingLength < 1e-6f) {
          return point;
     }
     float outgoingLength = glm::length(point - joint);
     if (outgoingLength < 1e-6f) {
          outgoingLength = incomingLength;
     }
     return joint + incoming / incomingLength * outgoingLength;
}

void SplineCurve::buildPointsMatrices() {
     for (int index = 0; index < segmentCount; index++) {
          for (int i = 0; i < 4; i++) {
               pointsMatrices[index][i] = pointTransforms.at(3 * index + i)->getPosition();
          }
     }
}

void SplineCurve::cachePositions() {
     cachedPositions.clear();
     for (TransformComponent* pointTransform : pointTransforms) {
          cachedPositions.push_back(pointTransform->getPosition());
     }
}

void SplineCurve::setPointPosition(const int pointIndex, const glm::vec3 position) {
     TransformComponent* pointTransform = pointTransforms.at(pointIndex);
     pointTransform->modifyTranslate(position - pointTransform->getPosition(), true);
}

void SplineCurve::enforceContinuity() {
     isUpdating = true;
     for (int k = 1; k < segmentCount; k++) {
          setPointPosition(3 * k + 1, getConstrainedPoint(3 * k + 1));
     }
     isUpdating = false;
     cachePositions();
     buildPointsMatrices();
}

void SplineCurve::onPointMoved(const int pointIndex, const glm::vec3 delta) {
     if (continuity == Continuity::C0) {
          return;
     }
     const int lastIndex = static_cast<int>(pointTransforms.size()) - 1;

     if (pointIndex % 3 == 0) {
          if (pointIndex > 0) {
               setPointPosition(pointIndex - 1, pointTransforms.at(pointIndex - 1)->getPosition() + delta);
          }
          if (pointIndex < lastIndex) {
               setPointPosition(pointIndex + 1, pointTransforms.at(pointIndex + 1)->getPosition() + delta);
          }
          return;
     }

     const bool isOutgoing = pointIndex % 3 == 1;
     const int jointIndex = isOutgoing ? pointIndex - 1 : pointIndex + 1;
     const int oppositeIndex = isOutgoing ? pointIndex - 2 : pointIndex + 2;
     if (jointIndex == 0 || jointIndex == lastIndex) {
          return;
     }

     const glm::vec3 joint = pointTransforms.at(jointIndex)->getPosition();
     const glm::vec3 handle = pointTransforms.at(pointIndex)->getPosition() - joint;

     if (continuity == Continuity::C1) {
          setPointPosition(oppositeIndex, joint - handle);
          return;
     }

     const float handleLength = glm::length(handle);
     if (handleLength < 1e-6f) {
          return;
     }
     float oppositeLength = glm::length(pointTransforms.at(oppositeIndex)->getPosition() - joint);
     if (oppositeLength < 1e-6f) {
          oppositeLength = handleLength;
     }
     setPointPosition(oppositeIndex, joint - handle / handleLength * oppositeLength);
}

void SplineCurve::updateObserver() {
     if (isUpdating) {
          return;
     }
     isUpdating = true;
     for (int i = 0; i < pointTransforms.size(); i++) {
          const glm::vec3 position = pointTransforms.at(i)->getPosition();
          if (position != cachedPositions.at(i)) {
               onPointMoved(i, position - cachedPositions.at(i));
               break;
          }
     }
     isUpdating = false;
     cachePositions();
     buildPointsMatrices();
}

void SplineCurve::setContinuity(const Continuity continuity) {
     this->continuity = continuity;
     enforceContinuity();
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

int SplineCurve::getSegmentCount() {
     return segmentCount;
}

Continuity SplineCurve::getContinuity() const {
     return continuity;
}