/**
 * @file DrawableObject.h
 * @author Adam Hrcek
 * @login HRC0018
 */

#pragma once

class Model;
class ShaderProgram;
class Transformation;

class DrawableObject
{
public:
	DrawableObject(const Model* model, const ShaderProgram* shaderProgram, Transformation* transformation);
	~DrawableObject();

	DrawableObject(const DrawableObject&) = delete;
	DrawableObject& operator=(const DrawableObject&) = delete;

	void draw() const;

private:
	const Model* model;
	const ShaderProgram* shaderProgram;
	Transformation* transformation;
};