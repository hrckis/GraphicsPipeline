/***
 * @file TransformationFactory.cpp
 * 
 * @brief Implementation of the TransformationFactory.
 * 
 * @author Adam Hrcek
 * 
 * @login HRC0018
 * 
 * @year 2026
 */

#include "Transformations/TransformationFactory.h"
#include "Transformations/TransformationComposite.h"
#include "Transformations/Translation.h"
#include "Transformations/Rotation.h"
#include "Transformations/Scale.h"

TransformationComposite* createTransformation(const glm::vec3& position, float scale, const glm::vec3& rotation)
{
	TransformationComposite* t = new TransformationComposite();
	t->addTransformation(new Translation(position));
	t->addTransformation(new Rotation(rotation.z, glm::vec3(0.0f, 0.0f, 1.0f)));
	t->addTransformation(new Rotation(rotation.y, glm::vec3(0.0f, 1.0f, 0.0f)));
	t->addTransformation(new Rotation(rotation.x, glm::vec3(1.0f, 0.0f, 0.0f)));
	t->addTransformation(new Scale(scale));
	return t;
}