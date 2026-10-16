/**
 * @file DrawableObject.cpp
 * @author Adam Hrcek
 * @login HRC0018
 */

#include "DrawableObject.h"

#include "Model.h"
#include "ShaderProgram.h"
#include "Transformations/Transformation.h"

DrawableObject::DrawableObject(const Model* model, const ShaderProgram* shaderProgram, Transformation* transformation)
	: model(model), shaderProgram(shaderProgram), transformation(transformation)
{
}

DrawableObject::~DrawableObject()
{
	delete transformation;
}

void DrawableObject::draw() const
{
	shaderProgram->setShaderProgram();
	shaderProgram->setUniform("modelMatrix", transformation->getMatrix());
	model->draw();
	shaderProgram->resetShaderProgram();
}
