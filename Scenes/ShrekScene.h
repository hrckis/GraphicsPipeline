/**
 * @file ShrekScene.h
 * @author Adam Hrcek
 * @login HRC0018
 */

#pragma once
#include "Scenes/Scene.h"

class Model;
class ShaderProgram;
class Texture;
class CubeMap;

class ShrekScene : public Scene {
public:
	ShrekScene(const Model* shrekModel, const Model* fionaModel, const Model* toiletModel, const Model* skyboxModel, const Model* loginModel,
		ShaderProgram* textureShader, ShaderProgram* skyboxShader, ShaderProgram* loginShader,
		const Texture* shrekTexture, const Texture* fionaTexture, const Texture* toiletTexture, const CubeMap* skyboxCubeMap);
};
