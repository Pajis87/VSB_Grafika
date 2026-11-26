// This file was created by Pavel Brazda - BRA0241

#include "Subject.h"


void Subject::attach(Observer* observer) {
	if (std::find(this->observers.begin(), this->observers.end(), observer) != this->observers.end()) {
		return;
	}
	this->observers.push_back(observer);
}

void Subject::detach(Observer* observer) {
	auto it = std::find(this->observers.begin(), this->observers.end(), observer);
	if (it != this->observers.end()) {
		this->observers.erase(it);
	}
}

void Subject::notify() {
	for (Observer* observer : this->observers) {
		observer->updateObserver();
	}
}
