/**
* @file Translation.h
*
* @brief Declaration of the Translation class.
*
* @author Adam Hrcek
*
* @login HRC0018
*
* @year 2026
*/

#pragma once
#include "Transformation.h"
#include <glm/vec3.hpp>

class Translation : public Transformation
{
public:
	Translation(const glm::vec3& offset);
	glm::mat4 getMatrix() const override;
private:
	glm::vec3 offset;
};