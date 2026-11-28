/**
 * @file ForestScene.h
 * @author Adam Hrcek
 * @login HRC0018
 */

#pragma once
#include "Scenes/Scene.h"
#include <map>

class Model;
class ShaderProgram;
class Texture;

class ForestScene : public Scene {
public:
	ForestScene(const Model* treeModel, Model* bushesModel, const Model* plainModel, const Model* moonModel, const Model* loginModel, const Model* sphereModel,
		ShaderProgram* treeShader, ShaderProgram* grassShader, ShaderProgram* groundShader, ShaderProgram* moonShader, ShaderProgram* orangeBallShader, ShaderProgram* loginShader, ShaderProgram* fireflyShader,
		const Texture* grassTexture);

protected:
	void onMovingObjectRemoved(DrawableObject* object) override;

private:
	std::map<DrawableObject*, Light*> fireflies;
};
