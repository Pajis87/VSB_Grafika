 // This file was created by Pavel Brazda - BRA0241

#include "Model.h"

Model::Model(const std::span<const float> vertexData, const std::vector<int> &attributeSizes) {
	this->vao = modelIndex;
	this->vbo = modelIndex;
	modelIndex++;

	glGenBuffers(1, &this->vbo);
	glBindBuffer(GL_ARRAY_BUFFER, this->vbo);
	glBufferData(GL_ARRAY_BUFFER, static_cast<int>(vertexData.size_bytes()), vertexData.data(), GL_STATIC_DRAW);

	glGenVertexArrays(1, &this->vao);
	glBindVertexArray(this->vao);


	int totalComponents = 0;
	for (const int size : attributeSizes) {
		totalComponents += size;
	}
	stride = totalComponents * static_cast<int>(sizeof(float));


	long byteOffset = 0;
	for (GLuint i = 0; i < static_cast<GLuint>(attributeSizes.size()); ++i) {
		glEnableVertexAttribArray(i);
		glVertexAttribPointer(
			i,
			attributeSizes[i],
			GL_FLOAT,
			GL_FALSE,
			stride,
			reinterpret_cast<GLvoid *>(byteOffset)
		);
		byteOffset += attributeSizes[i] * static_cast<int>(sizeof(float));
	}
	glBindBuffer(GL_ARRAY_BUFFER, this->vbo);

	this->vertexCount = static_cast<int>(vertexData.size_bytes()) / stride;
}

void Model::draw(const GLuint instanceVbo, const int instanceCount) {
	glBindVertexArray(vao);

	// A mat4 attribute takes 4 locations (one vec4 column each).
	// Pointers are set on every draw, because a Model can be shared by several objects,
	// each with its own instance buffer, and the VAO only remembers the last one.
	glBindBuffer(GL_ARRAY_BUFFER, instanceVbo);
	for (GLuint i = 0; i < 4; i++) {
		const GLuint location = 3 + i;
		glEnableVertexAttribArray(location);
		glVertexAttribPointer(location, 4, GL_FLOAT, GL_FALSE, sizeof(glm::mat4), reinterpret_cast<void*>(i * sizeof(glm::vec4)));
		glVertexAttribDivisor(location, 1);
	}

	glDrawArraysInstanced(this->primitive, 0, this->vertexCount, instanceCount);
}

int Model::modelIndex = 0;