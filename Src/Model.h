// This file was created by Pavel Brazda - BRA0241

#ifndef MODEL_H
#define MODEL_H

#include "includer.h"

class Model {
public:
	Model(std::span<const float> vertexData, std::vector<int> attributeSizes);
	virtual ~Model() = default;
	void setStride(int stride);
	// Every draw is instanced: instanceVbo holds one glm::mat4 per instance (attribute locations 3-6).
	// Non-instanced objects pass a buffer with a single identity matrix and instanceCount = 1.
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