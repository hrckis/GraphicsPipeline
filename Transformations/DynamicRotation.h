/**
 * @file DynamicRotation.h
 * @author Adam Hrcek
 * @login HRC0018
 */

#pragma once
#include "Transformation.h"
#include <glm/vec3.hpp>

class DynamicRotation : public Transformation
{
public:
	DynamicRotation(float angularSpeed, const glm::vec3& axis);
	glm::mat4 getMatrix() const override;

private:
	float angularSpeed;
	glm::vec3 axis;
};