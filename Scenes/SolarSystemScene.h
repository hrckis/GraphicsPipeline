/**
 * @file SolarSystemScene.h
 * @author Adam Hrcek
 * @login HRC0018
 */

#pragma once
#include "Scenes/Scene.h"

class Model;
class ShaderProgram;

class SolarSystemScene : public Scene {
public:
	SolarSystemScene(const Model* sunModel, const Model* earthModel, const Model* moonModel, ShaderProgram* basic);
};
