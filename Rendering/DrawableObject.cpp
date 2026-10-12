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
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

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
	//shaderProgram->setUniform("viewMatrix", glm::lookAt(glm::vec3(1.0f, 0.0f, 0.0f), glm::vec3(1.f, 0.f, 0.f), glm::vec3(0.f, 1.f, 0.f)));
	//shaderProgram->setUniform("projectMatrix", glm::perspective(glm::radians(60.0f), 4.0f / 3.0f, 0.1f, 100.0f));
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