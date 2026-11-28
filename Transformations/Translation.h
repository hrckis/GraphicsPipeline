/**
 * @file Translation.h
 * @author Adam Hrcek
 * @login HRC0018
 */

#pragma once
#include "Transformation.h"
#include <glm/vec3.hpp>

class Translation : public Transformation
{
public:
	Translation(const glm::vec3& offset);
	glm::mat4 getMatrix() const override;
	void setOffset(const glm::vec3& offset);
private:
	glm::vec3 offset;
};