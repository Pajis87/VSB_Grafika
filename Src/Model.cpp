// This file was created by Pavel Brazda - BRA0241

#include "Model.h"

Model::Model(std::span<const float> vertexData, std::vector<int> attributeSizes) {
	this->vao = Model::modelIndex;
	this->vbo = Model::modelIndex;
	Model::modelIndex++;

	glGenBuffers(1, &this->vbo);
	glBindBuffer(GL_ARRAY_BUFFER, this->vbo);
	glBufferData(GL_ARRAY_BUFFER, vertexData.size_bytes(), vertexData.data(), GL_STATIC_DRAW);

	glGenVertexArrays(1, &this->vao);
	glBindVertexArray(this->vao);


	int totalComponents = 0;
	for (int size : attributeSizes) {
		totalComponents += size;
	}
	const int stride = totalComponents * sizeof(float);
	this->setStride(stride);


	int byteOffset = 0;
	for (GLuint i = 0; i < static_cast<GLuint>(attributeSizes.size()); ++i) {
		glEnableVertexAttribArray(i);
		glVertexAttribPointer(
			i,
			attributeSizes[i],
			GL_FLOAT,
			GL_FALSE,
			stride,
			(GLvoid*)byteOffset
		);
		byteOffset += attributeSizes[i] * sizeof(float);
	}
	glBindBuffer(GL_ARRAY_BUFFER, this->vbo);

	this->vertexCount = vertexData.size_bytes() / stride;
}


void Model::setStride(int stride) {
	this->stride = stride;
}

void Model::draw() {
	glBindVertexArray(vao);
	glDrawArrays(GL_TRIANGLES, 0, this->vertexCount);
}

void Model::drawInstanced(const GLuint instanceVbo, const int instanceCount) {
	glBindVertexArray(vao);

	// A mat4 attribute takes 4 locations (one vec4 column each).
	// Pointers are set on every draw, because a Model can be shared by several instanced objects,
	// each with its own instance buffer, and the VAO only remembers the last one.
	glBindBuffer(GL_ARRAY_BUFFER, instanceVbo);
	for (GLuint i = 0; i < 4; i++) {
		const GLuint location = 3 + i;
		glEnableVertexAttribArray(location);
		glVertexAttribPointer(location, 4, GL_FLOAT, GL_FALSE, sizeof(glm::mat4), reinterpret_cast<void*>(i * sizeof(glm::vec4)));
		glVertexAttribDivisor(location, 1);
	}

	glDrawArraysInstanced(GL_TRIANGLES, 0, this->vertexCount, instanceCount);

	// Disable again so non-instanced draws of this model are not affected
	for (GLuint i = 0; i < 4; i++) {
		glDisableVertexAttribArray(3 + i);
	}
}

int Model::modelIndex = 0;