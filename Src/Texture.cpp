// This file was created by Pavel Brazda - BRA0241

#include "Texture.h"

Texture::Texture(const std::string& path) {
    target = GL_TEXTURE_2D;
    int width, height, channels;
    stbi_set_flip_vertically_on_load(true);
    unsigned char* data = stbi_load(path.c_str(), &width, &height, &channels, 4);
    if (!data) {
        throw std::invalid_argument("Error loading texture: " + path);
    }

    initFromData(data, width, height, GL_LINEAR_MIPMAP_LINEAR, GL_LINEAR, true);
    stbi_image_free(data);
}

Texture::Texture(const unsigned char* rgbaData, const int width, const int height) {
    target = GL_TEXTURE_2D;
    initFromData(rgbaData, width, height, GL_NEAREST, GL_NEAREST, false);
}

Texture::Texture(const std::vector<std::string>& faces) {
    target = GL_TEXTURE_CUBE_MAP;
    glGenTextures(1, &textureID);
    glBindTexture(GL_TEXTURE_CUBE_MAP, textureID);

    stbi_set_flip_vertically_on_load(false);

    int width, height, channels;
    for (unsigned int i = 0; i < faces.size(); i++) {
        unsigned char* data = stbi_load(faces[i].c_str(), &width, &height, &channels, 4);
        if (!data) {
            glDeleteTextures(1, &textureID);
            textureID = 0;
            throw std::invalid_argument("Failed to load cubemap face: " + faces[i]);
        }

        glTexImage2D(
            GL_TEXTURE_CUBE_MAP_POSITIVE_X + i,
            0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, data
        );
        stbi_image_free(data);
    }

    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);
}

Texture::~Texture() {
    if (textureID != 0) {
        glDeleteTextures(1, &textureID);
    }
}

void Texture::bind(const GLuint slot) const {
    glActiveTexture(GL_TEXTURE0 + slot);
    glBindTexture(target, textureID);
}

void Texture::initFromData(const unsigned char* data, const int width, const int height, const GLenum minFilter, const GLenum magFilter, const bool mipmaps) {
    glGenTextures(1, &textureID);
    glBindTexture(GL_TEXTURE_2D, textureID);

    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);
    if (mipmaps) {
        glGenerateMipmap(GL_TEXTURE_2D);
    }

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, minFilter);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, magFilter);
}