/**
* @file Rotation.h
*
* @brief Declaration of the Rotation class.
*
* @author Adam Hrcek
*
* @login HRC0018
*
* @year 2026
*/

#pragma once

#include "Transformation.h"
#include <glm/vec3.hpp>

class Rotation : public Transformation
{
public:
	Rotation(float angle, const glm::vec3& axis);
	glm::mat4 getMatrix() const override;

protected:
	float angle;
	glm::vec3 axis;
};