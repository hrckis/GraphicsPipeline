/**
* @file Transformation.h
*
* @brief Declaration of the Transformation class.
*
* @author Adam Hrcek
*
* @login HRC0018
*
* @year 2026
*/

#pragma once
#include <glm/mat4x4.hpp>

class Transformation
{
public:
	virtual ~Transformation() = default;
	virtual glm::mat4 getMatrix() const = 0;
	virtual void update(float deltaTime) 
	{
	}
};
