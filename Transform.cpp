// This file was created by Pavel Brazda - BRA0241

#include "Transform.h"
#include "TransformComposite.h"


TransformComponent* Transform::add(std::unique_ptr<TransformComponent> child) {
    if (!root) {
        root = std::move(child);
        return root.get();
    }

    if (auto* composite = dynamic_cast<TransformComposite*>(root.get())) {
        return composite->add(std::move(child));
    }
    else {
        auto newRoot = std::make_unique<TransformComposite>();
        newRoot->add(std::move(root));
        TransformComponent* added = newRoot->add(std::move(child));
        root = std::move(newRoot);
        return added;
    }
}

glm::mat4 Transform::getMatrix() {
    if (root) {
        return root->getMatrix();
    }
    return glm::mat4(1.0f);
}
