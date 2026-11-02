/**
 * @file BacklightScene.h
 * @author Adam Hrcek
 * @login HRC0018
 */

#pragma once
#include "Scenes/Scene.h"

class Model;
class ShaderProgram;

class BacklightScene : public Scene {
public:
	BacklightScene(const Model* sphereModel, const Model* loginModel,
		ShaderProgram* phongNoCheckShader, ShaderProgram* loginShader);
};
