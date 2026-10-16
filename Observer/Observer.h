/**
 * @file Observer.h
 * @author Adam Hrcek
 * @login HRC0018
 */

#pragma once

template <typename T>
class Observer
{
public:
	virtual ~Observer() = default;
	virtual void update(const T& subject) = 0;
};
