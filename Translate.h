// This file was created by Pavel Brazda - BRA0241

#ifndef TRANSLATE_H
#define TRANSLATE_H

#include "gl_includer.h"
#include "TransformComponent.h"

class Translate : public TransformComponent {
public:
    Translate(const glm::vec3& offset);
    glm::mat4 getMatrix() override;
    void setTranslation(const glm::vec3& offset);
private:
    glm::vec3 translation;
};

#endif