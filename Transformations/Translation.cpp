/**
* @file Translation.cpp
*
* @brief Definition of the Translation class.
*
* @author Adam Hrcek
*
* @login HRC0018
*
* @year 2026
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