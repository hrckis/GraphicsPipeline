/**
 * @file BezierMovement.h
 * @author Adam Hrcek
 * @login HRC0018
 */

#pragma once
#include "Transformation.h"
#include <vector>
#include <glm/vec3.hpp>

class BezierMovement : public Transformation
{
public:
	BezierMovement(const std::vector<glm::vec3>& points, float speed);
	glm::mat4 getMatrix() const override;

	void setPoint(int index, const glm::vec3& point);

private:
	std::vector<glm::vec3> points;
	float speed;
};
