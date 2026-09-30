#include "DrawableObject.h"

#include <glad/gl.h>

#include "Model.h"
#include "ShaderProgram.h"

DrawableObject::DrawableObject(const Model* model, const ShaderProgram* shaderProgram, const Transformation& transformation)
	: model(model), shaderProgram(shaderProgram), transformation(transformation)
{
}

void DrawableObject::draw() const
{
	shaderProgram->setShaderProgram();
	transformation.setUniforms(*shaderProgram);
	model->draw();
	glUseProgram(0);
}

Transformation& DrawableObject::getTransformation()
{
	return transformation;
}