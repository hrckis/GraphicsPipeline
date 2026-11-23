/**
 * @file DrawableObject.h
 * @author Adam Hrcek
 * @login HRC0018
 */

#pragma once

class Model;
class ShaderProgram;
class Transformation;
class Texture;

class DrawableObject
{
public:
	DrawableObject(const Model* model, const ShaderProgram* shaderProgram, Transformation* transformation, const Texture* texture = nullptr);
	~DrawableObject();

	DrawableObject(const DrawableObject&) = delete;
	DrawableObject& operator=(const DrawableObject&) = delete;

	void draw() const;

	void setID(int id);
	int getID() const;

private:
	int id = 0;
	const Model* model;
	const ShaderProgram* shaderProgram;
	Transformation* transformation;
	const Texture* texture;
};