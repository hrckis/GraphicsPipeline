/**
 * @file ForestScene.cpp
 * @author Adam Hrcek
 * @login HRC0018
 */

#include "Scenes/ForestScene.h"
#include "DrawableObject.h"
#include "Transformations/TransformationComposite.h"
#include "Transformations/Translation.h"
#include "Transformations/Rotation.h"
#include "Transformations/Scale.h"
#include <random>
#include <glm/gtc/constants.hpp>

ForestScene::ForestScene(const Model* treeModel, const Model* bushesModel, const Model* plainModel, const Model* clockModel, const Model* moonModel, const Model* loginModel, const Model* fireflyModel,
	ShaderProgram* treeShader, ShaderProgram* bushShader, ShaderProgram* groundShader, ShaderProgram* clockShader, ShaderProgram* basicShader, ShaderProgram* loginShader, ShaderProgram* fireflyShader)
{
	addShaderProgram(treeShader);
	addShaderProgram(bushShader);
	addShaderProgram(groundShader);
	addShaderProgram(clockShader);
	addShaderProgram(basicShader);
	addShaderProgram(loginShader);
	addShaderProgram(fireflyShader);

	getCamera().setPosition(glm::vec3(0.0f, 1.7f, 35.0f));

	glm::vec3 fireflyPosition = glm::vec3(1.5f, 1.5f, 30.5f);
	getLight().setPosition(fireflyPosition);
	getLight().setColor(glm::vec3(1.6f, 2.0f, 0.8f));
	getLight().setAttenuation(1.0f, 0.22f, 0.2f);

	addObject(new DrawableObject(plainModel, groundShader, new Scale(glm::vec3(40.0f, 1.0f, 40.0f))));

	std::mt19937 generator(2);

	std::uniform_real_distribution<float> position(-30.0f, 30.0f);
	std::uniform_real_distribution<float> angle(0.0f, glm::two_pi<float>());
	std::uniform_real_distribution<float> treeScale(0.4f, 0.7f);
	std::uniform_real_distribution<float> bushScale(1.5f, 3.0f);

	for (int i = 0; i < 80; i++)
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

	for (int i = 0; i < 60; i++)
	{
		float x = position(generator);
		float z = position(generator);
		float rotation = angle(generator);

		TransformationComposite* bushTransformation = new TransformationComposite();
		bushTransformation->addTransformation(new Translation(glm::vec3(x, 0.0f, z)));
		bushTransformation->addTransformation(new Rotation(rotation, glm::vec3(0.0f, 1.0f, 0.0f)));
		bushTransformation->addTransformation(new Scale(bushScale(generator)));
		addObject(new DrawableObject(bushesModel, bushShader, bushTransformation));
	}

	TransformationComposite* standingClockTransformation = new TransformationComposite();
	standingClockTransformation->addTransformation(new Translation(glm::vec3(0.0f, 2.0f, 28.0f)));
	standingClockTransformation->addTransformation(new Rotation(glm::pi<float>(), glm::vec3(0.0f, 1.0f, 0.0f)));
	standingClockTransformation->addTransformation(new Scale(glm::vec3(-1.0f, 1.0f, 1.0f)));
	addObject(new DrawableObject(clockModel, clockShader, standingClockTransformation));

	TransformationComposite* lyingClockTransformation = new TransformationComposite();
	lyingClockTransformation->addTransformation(new Translation(glm::vec3(0.0f, 0.0f, 30.0f)));
	lyingClockTransformation->addTransformation(new Rotation(-glm::half_pi<float>(), glm::vec3(1.0f, 0.0f, 0.0f)));
	lyingClockTransformation->addTransformation(new Rotation(glm::pi<float>(), glm::vec3(0.0f, 1.0f, 0.0f)));
	lyingClockTransformation->addTransformation(new Scale(glm::vec3(-1.0f, 1.0f, 1.0f)));
	addObject(new DrawableObject(clockModel, clockShader, lyingClockTransformation));

	TransformationComposite* moonTransformation = new TransformationComposite();
	moonTransformation->addTransformation(new Translation(glm::vec3(10.0f, 20.0f, -10.0f)));
	moonTransformation->addTransformation(new Scale(3.0f));
	addObject(new DrawableObject(moonModel, basicShader, moonTransformation));

	TransformationComposite* loginTransformation = new TransformationComposite();
	loginTransformation->addTransformation(new Translation(glm::vec3(-2.0f, 22.0f, -15.0f)));
	loginTransformation->addTransformation(new Scale(8.0f));
	addObject(new DrawableObject(loginModel, loginShader, loginTransformation));

	TransformationComposite* fireflyTransformation = new TransformationComposite();
	fireflyTransformation->addTransformation(new Translation(fireflyPosition));
	fireflyTransformation->addTransformation(new Scale(0.05f));
	addObject(new DrawableObject(fireflyModel, fireflyShader, fireflyTransformation));
}
