/**
 * @file BezierScene.h
 * @author Adam Hrcek
 * @login HRC0018
 */

#pragma once
#include "Scenes/Scene.h"

class Model;
class ShaderProgram;
class Texture;
class CubeMap;

class BezierScene : public Scene {
public:
	BezierScene(const Model* carModel, const Model* wallModel, const Model* plainModel, const Model* skyboxModel, const Model* loginModel,
		ShaderProgram* textureLitShader, ShaderProgram* groundShader, ShaderProgram* skyboxShader, ShaderProgram* loginShader,
		const Texture* carTexture, const Texture* wallTexture, const Texture* grassTexture, const CubeMap* skyboxCubeMap);
};
