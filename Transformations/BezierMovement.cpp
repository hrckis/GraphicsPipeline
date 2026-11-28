/**
 * @file BezierMovement.cpp
 * @author Adam Hrcek
 * @login HRC0018
 */

#include "BezierMovement.h"
#include <algorithm>
#include <cmath>
#include <glad/gl.h>
#include <GLFW/glfw3.h>
#include <glm/mat4x3.hpp>
#include <glm/matrix.hpp>
#include <glm/ext/matrix_transform.hpp>

BezierMovement::BezierMovement(const std::vector<glm::vec3>& points, float speed)
	: points(points), speed(speed)
{
}

glm::mat4 BezierMovement::getMatrix() const
{
	int segments = ((int)points.size() - 1) / 3;
	bool loop = points.front() == points.back();

	float phase = std::fmod((float)glfwGetTime() * speed, loop ? segments : 2.0f * segments);
	float s = phase <= segments ? phase : 2.0f * segments - phase;

	int i = std::min((int)s, segments - 1);
	float t = s - i;

	glm::mat4 A = glm::mat4(glm::vec4(-1.0f, 3.0f, -3.0f, 1.0f),
	                        glm::vec4(3.0f, -6.0f, 3.0f, 0.0f),
	                        glm::vec4(-3.0f, 3.0f, 0.0f, 0.0f),
	                        glm::vec4(1.0f, 0.0f, 0.0f, 0.0f));
	glm::mat4x3 B = glm::mat4x3(points[3 * i], points[3 * i + 1], points[3 * i + 2], points[3 * i + 3]);

	glm::vec4 parameters = glm::vec4(t * t * t, t * t, t, 1.0f);
	glm::vec3 position = parameters * A * glm::transpose(B);

	glm::vec4 derivative = glm::vec4(3.0f * t * t, 2.0f * t, 1.0f, 0.0f);
	glm::vec3 tangent = derivative * A * glm::transpose(B);
	if (phase > segments)
		tangent = -tangent;

	float angle = std::atan2(tangent.x, tangent.z);

	glm::mat4 M = glm::translate(glm::mat4(1.0f), position);
	return glm::rotate(M, angle, glm::vec3(0.0f, 1.0f, 0.0f));
}

void BezierMovement::setPoint(int index, const glm::vec3& point)
{
	points[index] = point;
}
