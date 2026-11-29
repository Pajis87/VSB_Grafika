// This file was created by Pavel Brazda - BRA0241

#ifndef MODEL_H
#define MODEL_H

#include "includer.h"

class Model {
public:
	Model(std::span<const float> vertexData, const std::vector<int> &attributeSizes);
	virtual ~Model() = default;
	virtual void draw(GLuint instanceVbo, int instanceCount);
protected:
	static int modelIndex;
	GLenum primitive = GL_TRIANGLES;
	int vertexCount;
	GLuint vao;
	GLuint vbo;
	int stride;
};

#endif