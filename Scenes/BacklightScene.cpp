/**
 * @file BacklightScene.cpp
 * @author Adam Hrcek
 * @login HRC0018
 */

#include "Scenes/BacklightScene.h"
#include "DrawableObject.h"
#include "Transformations/TransformationComposite.h"
#include "Transformations/Translation.h"
#include "Transformations/Scale.h"

BacklightScene::BacklightScene(const Model* sphereModel, const Model* loginModel,
	ShaderProgram* phongNoCheckShader, ShaderProgram* loginShader)
{
	addShaderProgram(phongNoCheckShader);
	addShaderProgram(loginShader);

	getCamera().setPosition(glm::vec3(0.0f, 0.0f, 1.6f));

	TransformationComposite* sphereTransformation = new TransformationComposite();
	sphereTransformation->addTransformation(new Translation(glm::vec3(0.0f, 0.0f, 0.8f)));
	sphereTransformation->addTransformation(new Scale(0.3f));
	addObject(new DrawableObject(sphereModel, phongNoCheckShader, sphereTransformation));

	TransformationComposite* loginTransformation = new TransformationComposite();
	loginTransformation->addTransformation(new Translation(glm::vec3(0.0f, -0.4f, 0.8f)));
	loginTransformation->addTransformation(new Scale(0.1f));
	addObject(new DrawableObject(loginModel, loginShader, loginTransformation));
}
