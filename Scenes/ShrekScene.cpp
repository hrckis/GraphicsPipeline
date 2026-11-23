/**
 * @file ShrekScene.cpp
 * @author Adam Hrcek
 * @login HRC0018
 */

#include "Scenes/ShrekScene.h"
#include "DrawableObject.h"
#include "Skybox.h"
#include "Transformations/TransformationComposite.h"
#include "Transformations/Translation.h"
#include "Transformations/Scale.h"

ShrekScene::ShrekScene(const Model* shrekModel, const Model* fionaModel, const Model* toiletModel, const Model* skyboxModel, const Model* loginModel,
	ShaderProgram* textureShader, ShaderProgram* skyboxShader, ShaderProgram* loginShader,
	const Texture* shrekTexture, const Texture* fionaTexture, const Texture* toiletTexture, const CubeMap* skyboxCubeMap)
{
	addShaderProgram(textureShader);
	addShaderProgram(skyboxShader);
	addShaderProgram(loginShader);

	getCamera().setPosition(glm::vec3(0.0f, 1.5f, 7.0f));

	setSkybox(new Skybox(skyboxModel, skyboxShader, skyboxCubeMap));

	addObject(new DrawableObject(shrekModel, textureShader, new Translation(glm::vec3(-1.7f, 0.0f, 0.0f)), shrekTexture));
	addObject(new DrawableObject(fionaModel, textureShader, new Translation(glm::vec3(1.5f, 0.0f, 0.0f)), fionaTexture));
	addObject(new DrawableObject(toiletModel, textureShader, new Translation(glm::vec3(0.0f, 0.0f, -2.5f)), toiletTexture));

	TransformationComposite* loginTransformation = new TransformationComposite();
	loginTransformation->addTransformation(new Translation(glm::vec3(0.0f, 4.0f, -2.5f)));
	loginTransformation->addTransformation(new Scale(0.5f));
	addObject(new DrawableObject(loginModel, loginShader, loginTransformation));
}
