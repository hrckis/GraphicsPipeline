/**
 * @file ForestScene.h
 * @author Adam Hrcek
 * @login HRC0018
 */

#pragma once
#include "Scenes/Scene.h"

class Model;
class ShaderProgram;

class ForestScene : public Scene {
public:
	ForestScene(const Model* treeModel, const Model* bushesModel, const Model* plainModel, const Model* clockModel, const Model* moonModel, const Model* loginModel, const Model* fireflyModel,
		ShaderProgram* treeShader, ShaderProgram* bushShader, ShaderProgram* groundShader, ShaderProgram* clockShader, ShaderProgram* basicShader, ShaderProgram* loginShader, ShaderProgram* fireflyShader);
};
