/**
* @file Scale.h
*
* @brief Declaration of the Scale class.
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

class Scale : public Transformation
{
public:
	Scale(const glm::vec3& factor);
	Scale(float factor);
	glm::mat4 getMatrix() const override;

private:
	glm::vec3 factor;
};