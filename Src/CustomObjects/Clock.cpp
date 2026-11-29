// This file was created by Pavel Brazda - BRA0241

#include "Clock.h"
#include <ctime>
#include <cstdio>


static bool getLocalTime(const time_t& rawTime, tm& result) {
#ifdef _WIN32
	return localtime_s(&result, &rawTime) == 0;
#else
	return localtime_r(&rawTime, &result) != nullptr;
#endif
}

Clock::Clock(Model* model, Material* material) : DrawableObject(model, material) {

}

void Clock::update() {
	const time_t raw_time = time(nullptr);
	struct tm t{};
	if (!getLocalTime(raw_time, t)) {
		perror("getLocalTime failed");
		seconds = 0;
		minutes = 0;
		hours = 0;
	}
	else {
		seconds = t.tm_sec;
		minutes = t.tm_min;
		hours = t.tm_hour;
	}

	secondsMatrix = glm::rotate(glm::mat4(1.0), -seconds * 2.0f * 3.141592653f / 60.0f, glm::vec3(0.0, 0.0, 1.0));
	minutesMatrix = glm::rotate(glm::mat4(1.0), -minutes * 2.0f * 3.141592653f / 60.0f - seconds * 2.0f * 3.141592653f / 60.0f / 60.0f, glm::vec3(0.0, 0.0, 1.0));
	hoursMatrix = glm::rotate(glm::mat4(1.0), -hours * 2.0f * 3.141592653f / 12.0f - minutes * 2.0f * 3.141592653f / 60.0f / 12.0f, glm::vec3(0.0, 0.0, 1.0));

	material->shaderProgram->setVariable("secondsMatrix", secondsMatrix);
	material->shaderProgram->setVariable("minutesMatrix", minutesMatrix);
	material->shaderProgram->setVariable("hoursMatrix", hoursMatrix);
}