/**
 * @file RandomMovement.cpp
 * @author Adam Hrcek
 * @login HRC0018
 */

#include "RandomMovement.h"
#include <random>
#include <glad/gl.h>
#include <GLFW/glfw3.h>
#include <glm/ext/matrix_transform.hpp>
#include <glm/trigonometric.hpp>

RandomMovement::RandomMovement(const glm::vec3& center, float radius)
	: center(center), radius(radius)
{
	static std::mt19937 generator(5);
	std::uniform_real_distribution<float> randomSpeed(0.3f, 1.0f);

	speed = glm::vec3(randomSpeed(generator), randomSpeed(generator), randomSpeed(generator));
}

glm::mat4 RandomMovement::getMatrix() const
{
	glm::vec3 position = center + radius * glm::sin((float)glfwGetTime() * speed);
	return glm::translate(glm::mat4(1.0f), position);
}
