/**
 * @file DynamicRotation.cpp
 * @author Adam Hrcek
 * @login HRC0018
 */

#include "DynamicRotation.h"
#include <glad/gl.h>
#include <GLFW/glfw3.h>
#include <glm/ext/matrix_transform.hpp>

DynamicRotation::DynamicRotation(float angularSpeed, const glm::vec3& axis)
	: angularSpeed(angularSpeed), axis(axis)
{
}

glm::mat4 DynamicRotation::getMatrix() const
{
	float angle = angularSpeed * (float)glfwGetTime();
	return glm::rotate(glm::mat4(1.0f), angle, axis);
}