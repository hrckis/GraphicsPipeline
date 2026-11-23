/**
 * @file TerrainScene.cpp
 * @author Adam Hrcek
 * @login HRC0018
 */

#include "Scenes/TerrainScene.h"
#include "DrawableObject.h"
#include "Skybox.h"
#include "Transformations/TransformationComposite.h"
#include "Transformations/Translation.h"
#include "Transformations/Rotation.h"
#include "Transformations/Scale.h"
#include "Transformations/LineMovement.h"
#include "Lights/Light.h"
#include <random>
#include <glm/gtc/constants.hpp>

TerrainScene::TerrainScene(const Model* terrainModel, const Model* treeModel, const Model* skyboxModel, const Model* loginModel, const Model* clockModel,
	ShaderProgram* terrainShader, ShaderProgram* treeShader, ShaderProgram* skyboxShader, ShaderProgram* loginShader, ShaderProgram* clockShader,
	const Texture* grassTexture, const CubeMap* skyboxCubeMap)
	: treeModel(treeModel), treeShader(treeShader)
{
	addShaderProgram(terrainShader);
	addShaderProgram(treeShader);
	addShaderProgram(skyboxShader);
	addShaderProgram(loginShader);
	addShaderProgram(clockShader);

	getCamera().setPosition(glm::vec3(0.0f, 6.2f, 30.0f));

	Light* light = new Light(LightType::Point);
	light->setPosition(glm::vec3(0.0f, 80.0f, 0.0f));
	light->setAttenuation(1.0f, 0.0f, 0.0f);
	addLight(light);

	setSkybox(new Skybox(skyboxModel, skyboxShader, skyboxCubeMap));

	DrawableObject* terrain = new DrawableObject(terrainModel, terrainShader, new Scale(0.5f), grassTexture);
	addObject(terrain);
	terrainID = terrain->getID();

	std::mt19937 generator(3);
	std::uniform_real_distribution<float> x(-20.0f, 15.0f);
	std::uniform_real_distribution<float> z(-15.0f, 20.0f);
	std::uniform_real_distribution<float> angle(0.0f, glm::two_pi<float>());
	std::uniform_real_distribution<float> treeScale(0.4f, 0.7f);

	for (int i = 0; i < 30; i++)
	{
		float treeX = x(generator);
		float treeZ = z(generator);
		float rotation = angle(generator);

		TransformationComposite* treeTransformation = new TransformationComposite();
		treeTransformation->addTransformation(new Translation(glm::vec3(treeX, 0.0f, treeZ)));
		treeTransformation->addTransformation(new Rotation(rotation, glm::vec3(0.0f, 1.0f, 0.0f)));
		treeTransformation->addTransformation(new Scale(treeScale(generator)));
		addObject(new DrawableObject(treeModel, treeShader, treeTransformation));
	}

	TransformationComposite* loginTransformation = new TransformationComposite();
	loginTransformation->addTransformation(new Translation(glm::vec3(0.0f, 8.0f, -20.0f)));
	loginTransformation->addTransformation(new Scale(4.0f));
	addObject(new DrawableObject(loginModel, loginShader, loginTransformation));

	Light* clockLight = new Light(LightType::Point);
	clockLight->setPosition(glm::vec3(0.0f, 5.0f, 23.0f));
	addLight(clockLight);

	TransformationComposite* standingClockTransformation = new TransformationComposite();
	standingClockTransformation->addTransformation(new Translation(glm::vec3(0.0f, 4.0f, 20.0f)));
	standingClockTransformation->addTransformation(new Rotation(glm::pi<float>(), glm::vec3(0.0f, 1.0f, 0.0f)));
	standingClockTransformation->addTransformation(new Scale(glm::vec3(-1.0f, 1.0f, 1.0f)));
	addObject(new DrawableObject(clockModel, clockShader, standingClockTransformation));

	TransformationComposite* lyingClockTransformation = new TransformationComposite();
	lyingClockTransformation->addTransformation(new Translation(glm::vec3(0.0f, 0.0f, 14.0f)));
	lyingClockTransformation->addTransformation(new Rotation(-glm::half_pi<float>(), glm::vec3(1.0f, 0.0f, 0.0f)));
	lyingClockTransformation->addTransformation(new Rotation(glm::pi<float>(), glm::vec3(0.0f, 1.0f, 0.0f)));
	lyingClockTransformation->addTransformation(new Scale(glm::vec3(-1.0f, 1.0f, 1.0f)));
	addObject(new DrawableObject(clockModel, clockShader, lyingClockTransformation));
}

void TerrainScene::placeModel(const glm::vec3& position, int id)
{
	if (id != terrainID)
		return;

	TransformationComposite* treeTransformation = new TransformationComposite();
	treeTransformation->addTransformation(new Translation(position));
	treeTransformation->addTransformation(new Scale(0.5f));
	addObject(new DrawableObject(treeModel, treeShader, treeTransformation));
}

void TerrainScene::addMovingModel(const glm::vec3& a, const glm::vec3& b)
{
	TransformationComposite* treeTransformation = new TransformationComposite();
	treeTransformation->addTransformation(new LineMovement(a, b, 0.3f));
	treeTransformation->addTransformation(new Scale(0.5f));
	addMovingObject(new DrawableObject(treeModel, treeShader, treeTransformation));
}
