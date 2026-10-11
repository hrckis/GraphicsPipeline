/**
* @file TransformationComposite.cpp
*
* @brief Definition of the TransformationComposite class.
*
* @author Adam Hrcek
*
* @login HRC0018
*
* @year 2026
*/

#include "TransformationComposite.h"

TransformationComposite::~TransformationComposite()
{
	for (Transformation* child : children)
		delete child;
}

void TransformationComposite::addTransformation(Transformation* transformation)
{
	children.push_back(transformation);
}

glm::mat4 TransformationComposite::getMatrix() const
{
	glm::mat4 M = glm::mat4(1.0f);
	for (Transformation* child : children)
		M = M * child->getMatrix();
	return M;
}

void TransformationComposite::update(float deltaTime)
{
	for (Transformation* child : children)
		child->update(deltaTime);
}