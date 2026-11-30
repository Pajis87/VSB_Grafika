// This file was created by Pavel Brazda - BRA0241

#ifndef TRANSLATE_H
#define TRANSLATE_H

#include "../../includer.h"
#include "TransformComponent.h"

class Translate : public TransformComponent {
public:
    Translate(const glm::vec3& offset);
    glm::mat4 getMatrix() override;

    void modifyTranslate(glm::vec3 translation, bool offset) override;
private:
    glm::vec3 translation;
};

#endif