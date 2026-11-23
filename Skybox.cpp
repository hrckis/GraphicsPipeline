/**
 * @file Skybox.cpp
 * @author Adam Hrcek
 * @login HRC0018
 */

#include "Skybox.h"

#include "Model.h"
#include "ShaderProgram.h"
#include "CubeMap.h"

Skybox::Skybox(const Model* model, const ShaderProgram* shaderProgram, const CubeMap* cubeMap)
	: model(model), shaderProgram(shaderProgram), cubeMap(cubeMap)
{
}

void Skybox::draw() const
{
	shaderProgram->setShaderProgram();
	cubeMap->bind();
	shaderProgram->setUniform("samplerTexture", (GLint)cubeMap->getUnit());
	model->draw();
	shaderProgram->resetShaderProgram();
}
