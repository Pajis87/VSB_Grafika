// This file was created by Pavel Brazda - BRA0241

#ifndef TRANSFORM_H
#define TRANSFORM_H

#include "gl_includer.h"
#include "TransformComponent.h"

class Transform {
private:
    std::unique_ptr<TransformComponent> root;
public:
	TransformComponent* add(std::unique_ptr<TransformComponent> child);
	glm::mat4 getMatrix();
};

#endif