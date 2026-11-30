// This file was created by Pavel Brazda - BRA0241

#ifndef SCALE_H
#define SCALE_H

#include "../../includer.h"
#include "TransformComponent.h"

class Scale : public TransformComponent {
public:
    Scale(const glm::vec3& factors);
    glm::mat4 getMatrix() override;

    void modifyScale(glm::vec3 factors, bool offset) override;
private:
    glm::vec3 factors;
};

#endif