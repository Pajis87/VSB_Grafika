// This file was created by Pavel Brazda - BRA0241

#ifndef COMPOSITE_TRANSFORM_H
#define COMPOSITE_TRANSFORM_H

#include "gl_includer.h"
#include "TransformComponent.h"

class TransformComposite : public TransformComponent {
private:
    std::vector<std::unique_ptr<TransformComponent>> transformations;
public:
    TransformComponent* add(std::unique_ptr<TransformComponent> transform);
    glm::mat4 getMatrix() override;
};

#endif