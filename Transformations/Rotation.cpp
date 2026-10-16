/**
 * @file Rotation.cpp
 * @author Adam Hrcek
 * @login HRC0018
 */

#include "Transformations/Rotation.h"
#include <glm/ext/matrix_transform.hpp>

Rotation::Rotation(float angle, const glm::vec3& axis) : angle(angle), axis(axis)
{
}

glm::mat4 Rotation::getMatrix() const
{
	return glm::rotate(glm::mat4(1.0f), angle, axis);
}