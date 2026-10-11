/**
* @file TransformationFactory.h
*
* @brief Declaration of the TransformationFactory class.
*
* @author Adam Hrcek
*
* @login HRC0018
*
* @year 2026
*/

#pragma once
#include <glm/vec3.hpp>

class TransformationComposite;

TransformationComposite* createTransformation(const glm::vec3& position, float scale, const glm::vec3& rotation);