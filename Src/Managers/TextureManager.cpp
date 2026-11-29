// This file was created by Pavel Brazda - BRA0241

#include "TextureManager.h"

Texture* TextureManager::getTexture(const std::string &path) {
    auto it = textures.find(path);
    if (it != textures.end()) {
        return it->second.get();
    }

    auto texture = std::make_unique<Texture>(path);
    Texture* ptr = texture.get();
    textures[path] = std::move(texture);
    return ptr;
}

Texture* TextureManager::getCubemap(const std::vector<std::string>& faces) {
    const std::string& key = faces.at(0);
    if (const auto it = textures.find(key); it != textures.end()) {
        return it->second.get();
    }

    auto cubemap = std::make_unique<Texture>(faces);
    Texture* ptr = cubemap.get();
    textures[key] = std::move(cubemap);
    return ptr;
}
