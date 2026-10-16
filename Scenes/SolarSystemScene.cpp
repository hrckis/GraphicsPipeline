/**
 * @file SolarSystemScene.cpp
 * @author Adam Hrcek
 * @login HRC0018
 */

#include "Scenes/SolarSystemScene.h"
#include "DrawableObject.h"
#include "Transformations/TransformationComposite.h"
#include "Transformations/Translation.h"
#include "Transformations/DynamicRotation.h"
#include "Transformations/Scale.h"

SolarSystemScene::SolarSystemScene(const Model* sunModel, const Model* earthModel, const Model* moonModel, ShaderProgram* basic)
{
	addShaderProgram(basic);

	getCamera().setPosition(glm::vec3(0.0f, 0.0f, 1.5f));

	TransformationComposite* sunTransformation = new TransformationComposite();
	sunTransformation->addTransformation(new DynamicRotation(0.2f, glm::vec3(0.0f, 1.0f, 0.0f)));
	sunTransformation->addTransformation(new Scale(0.25f));
	addObject(new DrawableObject(sunModel, basic, sunTransformation));

	TransformationComposite* earthTransformation = new TransformationComposite();
	earthTransformation->addTransformation(new DynamicRotation(0.5f, glm::vec3(0.0f, 1.0f, 0.0f)));
	earthTransformation->addTransformation(new Translation(glm::vec3(0.6f, 0.0f, 0.0f)));
	earthTransformation->addTransformation(new DynamicRotation(1.0f, glm::vec3(0.0f, 1.0f, 0.0f)));
	earthTransformation->addTransformation(new Scale(0.08f));
	addObject(new DrawableObject(earthModel, basic, earthTransformation));

	TransformationComposite* moonTransformation = new TransformationComposite();
	moonTransformation->addTransformation(new DynamicRotation(0.5f, glm::vec3(0.0f, 1.0f, 0.0f)));
	moonTransformation->addTransformation(new Translation(glm::vec3(0.6f, 0.0f, 0.0f)));
	moonTransformation->addTransformation(new DynamicRotation(2.0f, glm::vec3(0.0f, 1.0f, 0.0f)));
	moonTransformation->addTransformation(new Translation(glm::vec3(0.15f, 0.0f, 0.0f)));
	moonTransformation->addTransformation(new Scale(0.03f));
	addObject(new DrawableObject(moonModel, basic, moonTransformation));
}