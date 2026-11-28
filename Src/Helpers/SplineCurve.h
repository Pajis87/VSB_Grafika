// This file was created by Pavel Brazda - BRA0241

#ifndef SPLINE_CURVE_H
#define SPLINE_CURVE_H

#include "Curve.h"
#include "TransformComponent.h"
#include "../includer.h"


// C0 - segments only share their end points.
// G1 - additionally, tangents at joints point in the same direction (the length may differ).
// C1 - additionally, tangents at joints are equal (same direction and length).
// For G1/C1 the constraint is kept by moving the control point transforms themselves:
//  - on construction / setContinuity, point 3k+1 (k >= 1) is snapped to satisfy the constraint
//  - moving a handle (3k-1 or 3k+1) moves the opposite handle around the shared joint 3k
//    (C1 mirrors it, G1 only aligns its direction and keeps its length)
//  - moving a joint drags both of its handles along
// Control point transforms must support modifyTranslate(glm::vec3, bool), e.g. Translate.
enum class Continuity {
    C0,
    G1,
    C1
};

class SplineCurve: public Curve, Observer {
protected:
    int segmentCount;
    Continuity continuity;
    std::vector<glm::vec3> cachedPositions = std::vector<glm::vec3>(); // positions at last update, used to find the moved point
    bool isUpdating = false; // guards against reacting to notifications caused by our own adjustments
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
    void buildPointsMatrices();
    void cachePositions();
    glm::vec3 getConstrainedPoint(int pointIndex) const;
    void enforceContinuity();
    void onPointMoved(int pointIndex, glm::vec3 delta);
    void setPointPosition(int pointIndex, glm::vec3 position);
    void updateObserver() override;
public:
    SplineCurve(int segmentCount, std::vector<TransformComponent*> pointTransforms, Continuity continuity = Continuity::C0);
    glm::vec3 getValue(float t) override;

    float getSpeed(float t) override;
    glm::vec3 getDirection(float t) override;

    int getSegmentCount();
    Continuity getContinuity() const;
    void setContinuity(Continuity continuity);
};

inline int SplineCurve::getSegmentCount() {
    return segmentCount;
}

inline Continuity SplineCurve::getContinuity() const {
    return continuity;
}

#endif
