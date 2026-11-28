// This file was created by Pavel Brazda - BRA0241

#ifndef MODEL_H
#define MODEL_H

#include "includer.h"

class Model {
public:
	Model(std::span<const float> vertexData, std::vector<int> attributeSizes);
	virtual ~Model() = default;
	void setStride(int stride);
	virtual void draw();
	// Draws instanceCount copies, instanceVbo holds one glm::mat4 per instance (attribute locations 3-6)
	void drawInstanced(GLuint instanceVbo, int instanceCount);
protected:
	static int modelIndex;
	int vertexCount;
	GLuint vao;
	GLuint vbo;
	int stride;
};

#endif