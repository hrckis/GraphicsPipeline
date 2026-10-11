/**
* @file DrawableObject.cpp
*
* @brief Definition of the DrawableObject class.
*
* @author Adam Hrcek
*
* @login HRC0018
*
* @year 2026
*/

#include "Rendering/DrawableObject.h"

#include <glad/gl.h>

#include "Model.h"
#include "ShaderProgram.h"

DrawableObject::DrawableObject(const Model* model, const ShaderProgram* shaderProgram, Transformation* t)
	: model(model), shaderProgram(shaderProgram)
{
	world = new TransformationComposite();
	local = new TransformationComposite();

	transformation.addTransformation(world);
	transformation.addTransformation(t);
	transformation.addTransformation(local);
}

void DrawableObject::draw() const
{
	shaderProgram->setShaderProgram();
	shaderProgram->setUniform("modelMatrix", transformation.getMatrix());
	model->draw();
	glUseProgram(0);
}

TransformationComposite& DrawableObject::getWorldTransformation()
{
	return *world;
}

TransformationComposite& DrawableObject::getLocalTransformation()
{
	return *local;
}

void DrawableObject::update(float deltaTime)
{
	transformation.update(deltaTime);
}