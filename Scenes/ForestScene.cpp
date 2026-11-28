/**
 * @file ForestScene.cpp
 * @author Adam Hrcek
 * @login HRC0018
 */

#include "Scenes/ForestScene.h"
#include "DrawableObject.h"
#include "Model.h"
#include "Transformations/TransformationComposite.h"
#include "Transformations/Translation.h"
#include "Transformations/Rotation.h"
#include "Transformations/Scale.h"
#include "Transformations/RandomMovement.h"
#include "Lights/Light.h"
#include <cstdio>
#include <random>
#include <vector>
#include <glm/gtc/constants.hpp>
#include <glm/ext/matrix_transform.hpp>

ForestScene::ForestScene(const Model* treeModel, Model* bushesModel, const Model* plainModel, const Model* moonModel, const Model* loginModel, const Model* sphereModel,
	ShaderProgram* treeShader, ShaderProgram* grassShader, ShaderProgram* groundShader, ShaderProgram* moonShader, ShaderProgram* orangeBallShader, ShaderProgram* loginShader, ShaderProgram* fireflyShader,
	const Texture* grassTexture)
{
	addShaderProgram(treeShader);
	addShaderProgram(grassShader);
	addShaderProgram(groundShader);
	addShaderProgram(moonShader);
	addShaderProgram(orangeBallShader);
	addShaderProgram(loginShader);
	addShaderProgram(fireflyShader);

	getCamera().setPosition(glm::vec3(0.0f, 1.7f, 35.0f));

	setAmbient(glm::vec3(0.005f, 0.005f, 0.01f));

	glm::vec3 moonPosition = glm::vec3(-20.0f, 15.0f, 0.0f);
	Light* moonLight = new Light(LightType::Point);
	moonLight->setPosition(moonPosition);
	moonLight->setColor(glm::vec3(0.35f, 0.4f, 0.6f));
	moonLight->setAttenuation(1.0f, 0.02f, 0.0005f);
	addLight(moonLight);

	glm::vec3 ballPosition = glm::vec3(40.0f, 10.0f, -40.0f);
	Light* ballLight = new Light(LightType::Directional);
	ballLight->setDirection(-ballPosition);
	ballLight->setColor(glm::vec3(0.3f, 0.12f, 0.04f));
	addLight(ballLight);

	addObject(new DrawableObject(plainModel, groundShader, new Scale(glm::vec3(40.0f, 1.0f, 40.0f)), grassTexture));

	std::mt19937 generator(2);

	std::uniform_real_distribution<float> position(-30.0f, 30.0f);
	std::uniform_real_distribution<float> angle(0.0f, glm::two_pi<float>());
	std::uniform_real_distribution<float> treeScale(0.4f, 0.7f);
	std::uniform_real_distribution<float> bushScale(1.5f, 3.0f);

	for (int i = 0; i < 40; i++)
	{
		float x = position(generator);
		float z = position(generator);
		float rotation = angle(generator);

		TransformationComposite* treeTransformation = new TransformationComposite();
		treeTransformation->addTransformation(new Translation(glm::vec3(x, 0.0f, z)));
		treeTransformation->addTransformation(new Rotation(rotation, glm::vec3(0.0f, 1.0f, 0.0f)));
		treeTransformation->addTransformation(new Scale(treeScale(generator)));
		addObject(new DrawableObject(treeModel, treeShader, treeTransformation));
	}

	std::vector<glm::mat4> bushMatrices;
	for (int i = 0; i < 1000; i++)
	{
		float x = position(generator);
		float z = position(generator);
		float rotation = angle(generator);

		glm::mat4 M = glm::translate(glm::mat4(1.0f), glm::vec3(x, 0.0f, z));
		M = glm::rotate(M, rotation, glm::vec3(0.0f, 1.0f, 0.0f));
		M = glm::scale(M, glm::vec3(bushScale(generator)));
		bushMatrices.push_back(M);
	}
	bushesModel->setInstances(bushMatrices);
	addObject(new DrawableObject(bushesModel, grassShader, new TransformationComposite()));

	TransformationComposite* moonTransformation = new TransformationComposite();
	moonTransformation->addTransformation(new Translation(moonPosition));
	moonTransformation->addTransformation(new Scale(3.0f));
	addObject(new DrawableObject(moonModel, moonShader, moonTransformation));

	TransformationComposite* ballTransformation = new TransformationComposite();
	ballTransformation->addTransformation(new Translation(ballPosition));
	ballTransformation->addTransformation(new Scale(0.8f));
	addObject(new DrawableObject(sphereModel, orangeBallShader, ballTransformation));

	TransformationComposite* loginTransformation = new TransformationComposite();
	loginTransformation->addTransformation(new Translation(glm::vec3(-2.0f, 22.0f, -15.0f)));
	loginTransformation->addTransformation(new Scale(8.0f));
	addObject(new DrawableObject(loginModel, loginShader, loginTransformation));

	std::uniform_real_distribution<float> fireflyX(-12.0f, 12.0f);
	std::uniform_real_distribution<float> fireflyY(1.8f, 2.5f);
	std::uniform_real_distribution<float> fireflyZ(12.0f, 32.0f);

	for (int i = 0; i < 5; i++)
	{
		RandomMovement* fireflyMovement = new RandomMovement(glm::vec3(fireflyX(generator), fireflyY(generator), fireflyZ(generator)), 1.5f);

		TransformationComposite* fireflyTransformation = new TransformationComposite();
		fireflyTransformation->addTransformation(fireflyMovement);
		fireflyTransformation->addTransformation(new Scale(0.1f));
		DrawableObject* firefly = new DrawableObject(sphereModel, fireflyShader, fireflyTransformation);
		addMovingObject(firefly);

		Light* fireflyLight = new Light(LightType::Point);
		fireflyLight->setColor(glm::vec3(1.6f, 2.0f, 0.8f));
		fireflyLight->setAttenuation(1.0f, 0.7f, 1.8f);
		fireflyLight->setMovement(fireflyMovement);
		addLight(fireflyLight);

		fireflies[firefly] = fireflyLight;
	}
}

void ForestScene::onMovingObjectRemoved(DrawableObject* object)
{
	auto firefly = fireflies.find(object);
	if (firefly == fireflies.end())
		return;

	firefly->second->setColor(glm::vec3(0.0f));
	firefly->second->setMovement(nullptr);
	fireflies.erase(firefly);

	printf("Firefly caught, %d left\n", (int)fireflies.size());
	if (fireflies.empty())
		printf("All fireflies caught!\n");
}
