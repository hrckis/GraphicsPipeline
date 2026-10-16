/**
 * @file LoginScene.h
 * @author Adam Hrcek
 * @login HRC0018
 */

#pragma once
#include "Scenes/Scene.h"

class Model;
class ShaderProgram;

class LoginScene : public Scene {
public:
	LoginScene(const Model* loginModel, const ShaderProgram* normalShader);
};
