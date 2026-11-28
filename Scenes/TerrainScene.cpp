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
#include "Transformations/BezierMovement.h"
#include "Lights/Light.h"
#include <cstdio>
#include <random>
#include <glm/gtc/constants.hpp>

TerrainScene::TerrainScene(const Model* terrainModel, const Model* treeModel, const Model* skyboxModel, const Model* loginModel, const Model* clockModel, const Model* sphereModel,
	ShaderProgram* textureLitShader, ShaderProgram* treeShader, ShaderProgram* skyboxShader, ShaderProgram* loginShader, ShaderProgram* clockShader,
	ShaderProgram* phongShader, ShaderProgram* orangeBallShader,
	const Texture* grassTexture, const CubeMap* skyboxCubeMap)
	: treeModel(treeModel), treeShader(treeShader)
{
	addShaderProgram(textureLitShader);
	addShaderProgram(treeShader);
	addShaderProgram(skyboxShader);
	addShaderProgram(loginShader);
	addShaderProgram(clockShader);
	addShaderProgram(phongShader);
	addShaderProgram(orangeBallShader);

	getCamera().setPosition(glm::vec3(0.0f, 6.2f, 30.0f));

	Light* light = new Light(LightType::Point);
	light->setPosition(glm::vec3(0.0f, 80.0f, 0.0f));
	light->setAttenuation(1.0f, 0.0f, 0.0f);
	addLight(light);

	setSkybox(new Skybox(skyboxModel, skyboxShader, skyboxCubeMap));

	DrawableObject* terrain = new DrawableObject(terrainModel, textureLitShader, new Scale(0.5f), grassTexture);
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

	std::vector<glm::vec3> points = { glm::vec3(-8.0f, 3.0f, 15.0f), glm::vec3(-4.0f, 9.0f, 5.0f),
	                                  glm::vec3(4.0f, 9.0f, 5.0f),   glm::vec3(8.0f, 3.0f, 15.0f) };

	bezier = new BezierMovement(points, 0.2f);
	TransformationComposite* ballTransformation = new TransformationComposite();
	ballTransformation->addTransformation(bezier);
	ballTransformation->addTransformation(new Scale(0.5f));
	addObject(new DrawableObject(sphereModel, phongShader, ballTransformation));

	for (int i = 0; i < (int)points.size(); i++)
	{
		Translation* translation = new Translation(points[i]);
		TransformationComposite* pointTransformation = new TransformationComposite();
		pointTransformation->addTransformation(translation);
		pointTransformation->addTransformation(new Scale(0.2f));
		DrawableObject* point = new DrawableObject(sphereModel, orangeBallShader, pointTransformation);
		addObject(point);

		pointTranslations.push_back(translation);
		pointIDs.push_back(point->getID());
	}
}

void TerrainScene::placeModel(const glm::vec3& position, int id)
{
	for (int i = 0; i < (int)pointIDs.size(); i++)
	{
		if (id == pointIDs[i])
		{
			selectedPoint = i;
			printf("Control point %d selected\n", i);
			return;
		}
	}

	if (id != terrainID)
		return;

	if (selectedPoint != -1)
	{
		bezier->setPoint(selectedPoint, position);
		pointTranslations[selectedPoint]->setOffset(position);
		printf("Control point %d moved\n", selectedPoint);
		selectedPoint = -1;
		return;
	}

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
