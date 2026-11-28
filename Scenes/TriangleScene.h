/**
 * @file TriangleScene.h
 * @author Adam Hrcek
 * @login HRC0018
 */

#pragma once
#include "Scenes/Scene.h"

class Model;
class ShaderProgram;

class TriangleScene : public Scene {
public:
	TriangleScene(const Model* triangleModel, const Model* loginModel, ShaderProgram* triangleShader, ShaderProgram* loginShader);
};
