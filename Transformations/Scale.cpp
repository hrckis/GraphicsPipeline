/**
* @file Scale.cpp
*
* @brief Definition of the Scale class.
*
* @author Adam Hrcek
*
* @login HRC0018
*
* @year 2026
*/

#include "Scale.h"
#include <glm/ext/matrix_transform.hpp>

Scale::Scale(const glm::vec3& factor) : factor(factor)
{
}

Scale::Scale(float factor) : factor(glm::vec3(factor))
{
}

glm::mat4 Scale::getMatrix() const
{
	return glm::scale(glm::mat4(1.0f), factor);
}