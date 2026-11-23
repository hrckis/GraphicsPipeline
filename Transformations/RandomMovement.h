/**
 * @file RandomMovement.h
 * @author Adam Hrcek
 * @login HRC0018
 */

#pragma once
#include "Transformation.h"
#include <glm/vec3.hpp>

class RandomMovement : public Transformation
{
public:
	RandomMovement(const glm::vec3& center, float radius);
	glm::mat4 getMatrix() const override;

private:
	glm::vec3 center;
	float radius;
	glm::vec3 speed;
};
