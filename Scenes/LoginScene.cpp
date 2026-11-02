/**
 * @file LoginScene.cpp
 * @author Adam Hrcek
 * @login HRC0018
 */

#include "Scenes/LoginScene.h"
#include "DrawableObject.h"
#include "Transformations/TransformationComposite.h"
#include "Transformations/Translation.h"
#include "Transformations/DynamicRotation.h"
#include "Transformations/Scale.h"

LoginScene::LoginScene(const Model* loginModel, ShaderProgram* loginShader)
{
	addShaderProgram(loginShader);

	getCamera().setPosition(glm::vec3(0.0f, 0.0f, 1.0f));

	TransformationComposite* loginTransformation = new TransformationComposite();
	loginTransformation->addTransformation(new Translation(glm::vec3(0.0f, 0.0f, -1.0f)));
	loginTransformation->addTransformation(new DynamicRotation(1.2f, glm::vec3(0.0f, 1.0f, 0.0f)));
	loginTransformation->addTransformation(new Scale(0.9f));
	addObject(new DrawableObject(loginModel, loginShader, loginTransformation));
}