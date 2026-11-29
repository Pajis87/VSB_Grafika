// This file was created by Pavel Brazda - BRA0241

#include "CurveModel.h"

CurveModel::CurveModel(Curve* curve, const float maxT, const int sampleCount, const glm::vec3 color) // TODO: Look into this
	: Model(std::vector<float>(sampleCount * 6, 0.0f), {3, 3}), // TODO: move all these into body
	  curve(curve), maxT(maxT), sampleCount(sampleCount), color(color),
	  vertexData(sampleCount * 6) {
	if (sampleCount < 2) {
		throw std::invalid_argument("Curve model needs at least 2 samples."); // TODO: all exceptions should print caller
	}
	this->primitive = GL_LINE_STRIP;
}

void CurveModel::draw(const GLuint instanceVbo, const int instanceCount) {
	for (int i = 0; i < sampleCount; i++) {
		const float t = maxT * static_cast<float>(i) / static_cast<float>(sampleCount - 1);
		const glm::vec3 point = curve->getValue(t);
		const int offset = i * 6;
		vertexData[offset + 0] = point.x;
		vertexData[offset + 1] = point.y;
		vertexData[offset + 2] = point.z;
		vertexData[offset + 3] = color.r;
		vertexData[offset + 4] = color.g;
		vertexData[offset + 5] = color.b;
	}

	glBindBuffer(GL_ARRAY_BUFFER, vbo);
	glBufferSubData(GL_ARRAY_BUFFER, 0, static_cast<GLsizeiptr>(vertexData.size() * sizeof(float)), vertexData.data());

	Model::draw(instanceVbo, instanceCount);
}