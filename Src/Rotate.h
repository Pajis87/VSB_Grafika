// This file was created by Pavel Brazda - BRA0241

#ifndef ROTATION_H
#define ROTATION_H

#include "../gl_includer.h"
#include "../TransformComponent.h"

class Rotate : public TransformComponent {
public:
    Rotate(float angle, const glm::vec3& axis);
    void setAngle(float angle);
    glm::mat4 getMatrix() override;
private:
    float angleDegrees;
    glm::vec3 axis;
};

#endif