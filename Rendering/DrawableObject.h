/**
* @file DrawableObject.h
*
* @brief Declaration of the DrawableObject class.
*
* @author Adam Hrcek
*
* @login HRC0018
*
* @year 2026
*/

#pragma once
#include "Transformations/TransformationComposite.h"

class Model;
class ShaderProgram;

class DrawableObject
{
public:
	DrawableObject(const Model* model, const ShaderProgram* shaderProgram, Transformation* transformation);

	void draw() const;

	TransformationComposite& getWorldTransformation();
	TransformationComposite& getLocalTransformation();

	void update(float deltaTime);

private:
	const Model* model;
	const ShaderProgram* shaderProgram;

	TransformationComposite transformation;
	TransformationComposite* world;
	TransformationComposite* local;
};