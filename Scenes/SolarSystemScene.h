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
	SolarSystemScene(const Model* sunModel, const Model* earthModel, const Model* moonModel,
		const Model* spaceStationModel, const Model* spaceProbeModel, const Model* astronautModel, const Model* loginModel,
		ShaderProgram* sunShader, ShaderProgram* planetPhongShader, ShaderProgram* planetBlinnShader, ShaderProgram* loginShader);
};
