// This file was created by Pavel Brazda - BRA0241

#ifndef TRANSFORM_COMPONENT_H
#define TRANSFORM_COMPONENT_H

#include "gl_includer.h"

class TransformComponent {
public:
	virtual glm::mat4 getMatrix() = 0;
};

#endif