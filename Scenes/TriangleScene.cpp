/**
 * @file TriangleScene.cpp
 * @author Adam Hrcek
 * @login HRC0018
 */

#include "Scenes/TriangleScene.h"
#include "DrawableObject.h"
#include "Transformations/TransformationComposite.h"
#include "Transformations/Translation.h"
#include "Transformations/DynamicRotation.h"
#include "Transformations/Scale.h"

TriangleScene::TriangleScene(const Model* triangleModel, const Model* loginModel, ShaderProgram* triangleShader, ShaderProgram* loginShader)
{
	addShaderProgram(triangleShader);
	addShaderProgram(loginShader);

	getCamera().setPosition(glm::vec3(0.0f, 0.0f, 2.0f));

	addObject(new DrawableObject(triangleModel, triangleShader, new TransformationComposite()));

	TransformationComposite* loginTransformation = new TransformationComposite();
	loginTransformation->addTransformation(new Translation(glm::vec3(0.0f, -0.8f, 0.0f)));
	loginTransformation->addTransformation(new DynamicRotation(1.2f, glm::vec3(0.0f, 1.0f, 0.0f)));
	loginTransformation->addTransformation(new Scale(0.2f));
	addObject(new DrawableObject(loginModel, loginShader, loginTransformation));
}
