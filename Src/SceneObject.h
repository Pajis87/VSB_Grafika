// This file was created by Pavel Brazda - BRA0241

#ifndef SCENEOBJECT_H
#define SCENEOBJECT_H


#include "Helpers/Transforms/TransformComponent.h"
#include "Helpers/Transforms/NoTransform.h"

class SceneObject {
public:
    virtual ~SceneObject() = default;

    TransformComponent* getTransform() const;
    void setTransform(TransformComponent*);

    virtual void start();
    virtual void update();
protected:
    TransformComponent *transform = &no_transform;
private:
    inline static NoTransform no_transform{};
};

#endif
