/**
 * @file BallsScene.h
 * @author Adam Hrcek
 * @login HRC0018
 */

#pragma once
#include "Scenes/Scene.h"

class Model;
class ShaderProgram;

class BallsScene : public Scene {
public:
	BallsScene(const Model* sphereModel, const Model* loginModel, ShaderProgram* constantShader, ShaderProgram* lambertShader,
		ShaderProgram* phongShader, ShaderProgram* blinnShader, ShaderProgram* loginShader);
};