// This file was created by Pavel Brazda - BRA0241

#ifndef NO_TRANSFORM_H
#define NO_TRANSFORM_H

#include "../../includer.h"
#include "TransformComponent.h"

class NoTransform : public TransformComponent {
public:
    glm::mat4 getMatrix() override;
private:
};

#endif