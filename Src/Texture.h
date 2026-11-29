// This file was created by Pavel Brazda - BRA0241

#ifndef TEXTURE_H
#define TEXTURE_H

#include "../includer.h"

class Texture {
public:
    Texture(const std::string& path);
    Texture(const unsigned char* rgbaData, int width, int height);
    Texture(const std::vector<std::string>& faces);
    ~Texture();

    Texture(const Texture&) = delete;
    Texture& operator=(const Texture&) = delete;

    void bind(GLuint slot = 0) const;
    GLuint getID() const { return textureID; }

private:
    void initFromData(const unsigned char* data, int width, int height, GLenum minFilter, GLenum magFilter, bool mipmaps);

    GLuint textureID = 0;
    GLenum target = GL_TEXTURE_2D;
};

#endif