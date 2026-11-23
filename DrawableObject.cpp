/**
 * @file DrawableObject.cpp
 * @author Adam Hrcek
 * @login HRC0018
 */

#include "DrawableObject.h"

#include "Model.h"
#include "ShaderProgram.h"
#include "Texture.h"
#include "Transformations/Transformation.h"

DrawableObject::DrawableObject(const Model* model, const ShaderProgram* shaderProgram, Transformation* transformation, const Texture* texture)
	: model(model), shaderProgram(shaderProgram), transformation(transformation), texture(texture)
{
}

DrawableObject::~DrawableObject()
{
	delete transformation;
}

void DrawableObject::setID(int id)
{
	this->id = id;
}

int DrawableObject::getID() const
{
	return id;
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
	if (texture)
	{
		texture->bind();
		shaderProgram->setUniform("samplerTexture", (GLint)texture->getUnit());
	}
	model->draw();
	shaderProgram->resetShaderProgram();
}
