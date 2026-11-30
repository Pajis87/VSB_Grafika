// This file was created by Pavel Brazda - BRA0241

#ifndef TRANSFORM_COMPONENT_H
#define TRANSFORM_COMPONENT_H

#include "../../includer.h"
#include "../Subject.h"

class TransformComposite;

class TransformComponent : public Subject {
public:
	TransformComponent() = default;
	virtual ~TransformComponent() = default;

	virtual glm::mat4 getMatrix() = 0;

	virtual void modifyTranslate(glm::vec3 translation, bool offset);
	virtual void modifyRotate(float angle, bool offset);
	virtual void modifyScale(glm::vec3 factors, bool offset);

	virtual void modifyTranslate(int index, glm::vec3 translation, bool offset);
	virtual void modifyRotate(int index, float angle, bool offset);
	virtual void modifyScale(int index, glm::vec3 factors, bool offset);

	virtual TransformComposite* getComposite(int index);
	virtual glm::vec3 getPosition();
};

#endif