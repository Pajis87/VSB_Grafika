// This file was created by Pavel Brazda - BRA0241

#ifndef ROTATION_H
#define ROTATION_H

#include "../gl_includer.h"
#include "../TransformComponent.h"

class Rotate : public TransformComponent {
public:
    Rotate(float angle, const glm::vec3& axis);
    glm::mat4 getMatrix() override;

    void modifyRotate(float angle, bool offset) override;
private:
    float angleDegrees;
    glm::vec3 axis;
};

#endif