/**
 * @file LineMovement.h
 * @author Adam Hrcek
 * @login HRC0018
 */

#pragma once
#include "Transformation.h"
#include <glm/vec3.hpp>

class LineMovement : public Transformation
{
public:
	LineMovement(const glm::vec3& a, const glm::vec3& b, float speed);
	glm::mat4 getMatrix() const override;

private:
	glm::vec3 a;
	glm::vec3 b;
	float speed;
};
