/**
 * @file LineMovement.cpp
 * @author Adam Hrcek
 * @login HRC0018
 */

#include "LineMovement.h"
#include <cmath>
#include <glad/gl.h>
#include <GLFW/glfw3.h>
#include <glm/ext/matrix_transform.hpp>

LineMovement::LineMovement(const glm::vec3& a, const glm::vec3& b, float speed)
	: a(a), b(b), speed(speed)
{
}

glm::mat4 LineMovement::getMatrix() const
{
	float phase = std::fmod((float)glfwGetTime() * speed, 2.0f);
	float t = phase <= 1.0f ? phase : 2.0f - phase;

	glm::vec3 position = a + t * (b - a);
	return glm::translate(glm::mat4(1.0f), position);
}
