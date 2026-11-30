// This file was created by Pavel Brazda - BRA0241

#ifndef SPLINE_CURVE_H
#define SPLINE_CURVE_H

#include "Curve.h"
#include "Transforms/TransformComponent.h"
#include "../includer.h"


enum class Continuity {
    C0,
    G1,
    C1
};

class SplineCurve: public Curve, Observer {
protected:
    int segmentCount;
    Continuity continuity;
    std::vector<glm::vec3> cachedPositions = std::vector<glm::vec3>();
    bool isUpdating = false;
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


#endif
