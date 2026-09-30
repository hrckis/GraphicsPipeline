#pragma once

#include "Transformation.h"

class Model;
class ShaderProgram;

class DrawableObject
{
public:
	DrawableObject(const Model* model, const ShaderProgram* shaderProgram, const Transformation& transformation);

	void draw() const;

	Transformation& getTransformation();

private:
	const Model* model;
	const ShaderProgram* shaderProgram;
	Transformation transformation;
};