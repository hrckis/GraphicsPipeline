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
	//glm::mat4 modelMatrix = glm::mat4(
	//	1.0f, 0.0f, 0.0f, 0.0f,
	//	0.0f, 1.0f, 0.0f, 0.0f,
	//	0.0f, 0.0f, 1.0f, 0.0f,
	//	0.0f, 0.0f, 0.0f, 5.0f
	//);

	shaderProgram->setShaderProgram();
	//shaderProgram->setUniform("modelMatrix", transformation->getMatrix() * modelMatrix);
	shaderProgram->setUniform("modelMatrix", transformation->getMatrix());
	model->draw();
	shaderProgram->resetShaderProgram();
}
