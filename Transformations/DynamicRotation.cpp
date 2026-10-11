/**
* @file DynamicRotation.cpp
*
* @brief Definition of the DynamicRotation class.
*
* @author Adam Hrcek
*
* @login HRC0018
*
* @year 2026
*/

#include "DynamicRotation.h"

DynamicRotation::DynamicRotation(float angularSpeed, const glm::vec3& axis)
	: Rotation(0.0f, axis), angularSpeed(angularSpeed)
{
}

void DynamicRotation::update(float deltaTime)
{
	angle += angularSpeed * deltaTime;
}