/**
 * @file Observer.h
 * @author Adam Hrcek
 * @login HRC0018
 */

#pragma once

class Camera;
class Light;

class Observer
{
public:
	virtual ~Observer() = default;

	virtual void update(const Camera& camera) = 0;
	virtual void update(const Light& light) = 0;
};
