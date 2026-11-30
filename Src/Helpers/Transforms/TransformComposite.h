// This file was created by Pavel Brazda - BRA0241

#ifndef COMPOSITE_TRANSFORM_H
#define COMPOSITE_TRANSFORM_H

#include "../../includer.h"
#include "TransformComponent.h"

class TransformComposite : public TransformComponent {
    std::vector<TransformComponent*> transformations;
public:
    TransformComponent* add(TransformComponent* transform);
    glm::mat4 getMatrix() override;

    void modifyTranslate(int index, glm::vec3 translation, bool offset) override;
    void modifyRotate(int index, float angle, bool offset) override;
    void modifyScale(int index, glm::vec3 factors, bool offset) override;

    TransformComposite* getComposite(int index) override;
};

#endif