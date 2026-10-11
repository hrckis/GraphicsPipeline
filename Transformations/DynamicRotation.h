/**
* @file DynamicRotation.h
*
* @brief Declaration of the DynamicRotation class.
*
* @author Adam Hrcek
*
* @login HRC0018
*
* @year 2026
*/

#pragma once
#include "Transformations/Rotation.h"

class DynamicRotation : public Rotation
{
public:
	DynamicRotation(float angularSpeed, const glm::vec3& axis);
	void update(float deltaTime) override;

private:
	float angularSpeed;
};