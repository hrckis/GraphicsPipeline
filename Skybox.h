/**
 * @file Skybox.h
 * @author Adam Hrcek
 * @login HRC0018
 */

#pragma once

class Model;
class ShaderProgram;
class CubeMap;

class Skybox
{
public:
	Skybox(const Model* model, const ShaderProgram* shaderProgram, const CubeMap* cubeMap);

	void draw() const;

private:
	const Model* model;
	const ShaderProgram* shaderProgram;
	const CubeMap* cubeMap;
};
