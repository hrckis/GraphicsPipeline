/**
 * @file Subject.h
 * @author Adam Hrcek
 * @login HRC0018
 */

#pragma once
#include <algorithm>
#include <vector>
#include "Observer/Observer.h"

template <typename T>
class Subject
{
public:
	virtual ~Subject() = default;

	void attach(Observer<T>* observer)
	{
		observers.push_back(observer);
	}

	void detach(Observer<T>* observer)
	{
		observers.erase(std::remove(observers.begin(), observers.end(), observer), observers.end());
	}

	void notifyObservers() const
	{
		for (Observer<T>* observer : observers)
			observer->update(static_cast<const T&>(*this));
	}

private:
	std::vector<Observer<T>*> observers;
};
