/**
 * @file Subject.h
 * @author Adam Hrcek
 * @login HRC0018
 */

#pragma once
#include <vector>

#include "Observer/Observer.h"

class Subject
{
public:
	virtual ~Subject() = default;

	void attach(Observer* observer);
	void detach(Observer* observer);
	virtual void notifyObservers() const = 0;

protected:
	std::vector<Observer*> observers;
};
