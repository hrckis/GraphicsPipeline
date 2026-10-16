/**
 * @file Rotation.h
 * @author Adam Hrcek
 * @login HRC0018
 */

#pragma once

#include "Transformation.h"
#include <glm/vec3.hpp>

class Rotation : public Transformation
{
public:
	Rotation(float angle, const glm::vec3& axis);
	glm::mat4 getMatrix() const override;

private:
	float angle;
	glm::vec3 axis;
};