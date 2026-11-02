/**
 * @file NormalsScene.h
 * @author Adam Hrcek
 * @login HRC0018
 */

#pragma once
#include "Scenes/Scene.h"

class Model;
class ShaderProgram;

class NormalsScene : public Scene {
public:
	NormalsScene(const Model* sphereModel, const Model* loginModel,
		ShaderProgram* normalNoneShader, ShaderProgram* normalModelShader, ShaderProgram* phongShader, ShaderProgram* loginShader);
};
