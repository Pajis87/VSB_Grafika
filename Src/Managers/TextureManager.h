// This file was created by Pavel Brazda - BRA0241

#ifndef TEXTURE_MANAGER_H
#define TEXTURE_MANAGER_H

#include "../includer.h"
#include "../Texture.h"

class TextureManager {
public:
    TextureManager() = default;
    Texture* getTexture(const std::string& path);
    Texture* getCubemap(const std::vector<std::string>& faces);
private:
    std::map<std::string, std::unique_ptr<Texture>> textures;
};

#endif