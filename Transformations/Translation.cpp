/**
 * @file Translation.cpp
 * @author Adam Hrcek
 * @login HRC0018
 */

#include "Translation.h"
#include <glm/ext/matrix_transform.hpp>

Translation::Translation(const glm::vec3& offset) : offset(offset) 
{
}

glm::mat4 Translation::getMatrix() const
{
	return glm::translate(glm::mat4(1.0f), offset);
}

void Translation::setOffset(const glm::vec3& offset)
{
	this->offset = offset;
}
