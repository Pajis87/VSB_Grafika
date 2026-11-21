// This file was created by Pavel Brazda - BRA0241

#ifndef SCENEOBJECT_H
#define SCENEOBJECT_H


#include "TransformComponent.h"

class SceneObject {
public:
    virtual ~SceneObject() = default;
    TransformComponent* getTransform();
    void setTransform(TransformComponent*);
protected:
    TransformComponent *transform = nullptr;
};

#endif
