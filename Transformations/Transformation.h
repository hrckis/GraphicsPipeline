/**
 * @file Transformation.h
 * @author Adam Hrcek
 * @login HRC0018
 */

#pragma once
#include <glm/mat4x4.hpp>

class Transformation
{
public:
	virtual ~Transformation() = default;
	virtual glm::mat4 getMatrix() const = 0;
};
