// This file was created by Pavel Brazda - BRA0241

#ifndef CURVE_MODEL_H
#define CURVE_MODEL_H

#include "includer.h"
#include "Model.h"
#include "Helpers/Curve.h"

// Line strip model sampled from a curve. The samples are recomputed on every draw,
// so the line follows the curve when its control points move.
// Vertex layout is position + color, compatible with the "basic" shader (pos_color.vert).
class CurveModel : public Model { // TODO: Look into this
public:
	CurveModel(Curve* curve, float maxT, int sampleCount, glm::vec3 color = glm::vec3(1.0f, 1.0f, 0.0f));
	void draw(GLuint instanceVbo, int instanceCount) override;
private:
	Curve* curve;
	float maxT;
	int sampleCount;
	glm::vec3 color;
	std::vector<float> vertexData;
};

#endif