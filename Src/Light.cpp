// This file was created by Pavel Brazda - BRA0241

#include "Light.h"

Light::Light(const LightType type, const glm::vec3 color, const float intensity) {
	this->type = type;
	this->color = color;
	this->intensity = intensity;
}
Light::Light(const LightType type, const glm::vec3 color) {
	this->type = type;
	this->color = color;
}
Light::Light(const LightType type, const float intensity) {
	this->type = type;
	this->intensity = intensity;
}

Light::Light(const LightType type) {
	this->type = type;
}

void Light::updateObserver() {
	changed = true;
	notify();
}

GLLight Light::toGLLight() const {
	const glm::mat4& worldMat = this->transform->getMatrix();
	auto worldPos = glm::vec3(worldMat[3]);
	glm::vec3 dir = -glm::normalize(glm::vec3(worldMat[2]));

	GLLight gpuLight{};
	gpuLight.position_type = glm::vec4(worldPos, static_cast<float>(this->type));
	gpuLight.direction_intensity = glm::vec4(dir, this->intensity);
	gpuLight.color_enabled = glm::vec4(this->color, enabled ? 1.0f : 0.0f);
	gpuLight.attenuation = glm::vec4(this->attenuation, 0.0f);
	gpuLight.spotSize = glm::vec4(
		glm::cos(glm::radians(this->spotSize.x)),
		glm::cos(glm::radians(this->spotSize.y)),
		0.0f, 0.0f
	);
	return gpuLight;
}
