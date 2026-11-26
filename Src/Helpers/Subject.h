// This file was created by Pavel Brazda - BRA0241

#ifndef SUBJECT_H
#define SUBJECT_H

#include "../includer.h"
#include "Observer.h"


class Subject {
public:
	virtual void attach(Observer* observer);
	virtual void detach(Observer* observer);
	virtual void notify();
private:
	std::vector<Observer*> observers = std::vector<Observer*>();
};

#endif