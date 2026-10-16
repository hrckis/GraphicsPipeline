/**
 * @file ClockScene.h
 * @author Adam Hrcek
 * @login HRC0018
 */

#pragma once
#include "Scenes/Scene.h"

class Model;
class ShaderProgram;

class ClockScene : public Scene {
public:
	ClockScene(const Model* clockModel, const Model* plainModel, ShaderProgram* clockShader, ShaderProgram* groundShader);
};
