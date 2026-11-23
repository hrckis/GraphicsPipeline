/**
 * @file Subject.cpp
 * @author Adam Hrcek
 * @login HRC0018
 */

#include "Observer/Subject.h"

void Subject::attach(Observer* observer)
{
	observers.push_back(observer);
}

void Subject::detach(Observer* observer)
{
	std::erase(observers, observer);
}
