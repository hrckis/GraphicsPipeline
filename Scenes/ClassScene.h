/**
 * @file ClassScene.h
 * @author Adam Hrcek
 * @login HRC0018
 */

#pragma once
#include "Scenes/Scene.h"

class Model;
class ShaderProgram;
class Texture;
class CubeMap;

class ClassScene : public Scene {
public:
	ClassScene(const Model* classroomModel, const Model* doorModel, const Model* whiteboardModel, const Model* shrekModel,
		const Model* skyboxModel, const Model* loginModel,
		ShaderProgram* textureLitShader, ShaderProgram* skyboxShader, ShaderProgram* loginShader,
		const Texture* classroomTexture, const Texture* doorTexture, const Texture* whiteboardTexture, const Texture* shrekTexture,
		const CubeMap* skyboxCubeMap);
};
