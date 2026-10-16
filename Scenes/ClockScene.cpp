/**
 * @file ClockScene.cpp
 * @author Adam Hrcek
 * @login HRC0018
 */

#include "Scenes/ClockScene.h"
#include "DrawableObject.h"
#include "Transformations/TransformationComposite.h"
#include "Transformations/Translation.h"
#include "Transformations/Rotation.h"
#include "Transformations/Scale.h"
#include <glm/gtc/constants.hpp>

ClockScene::ClockScene(const Model* clockModel, const Model* plainModel, ShaderProgram* clockShader, ShaderProgram* groundShader)
{
	addShaderProgram(clockShader);

	getCamera().setPosition(glm::vec3(0.0f, 0.0f, 2.0f));

	TransformationComposite* clockTransformation = new TransformationComposite();
	clockTransformation->addTransformation(new Rotation(glm::pi<float>(), glm::vec3(0.0f, 1.0f, 0.0f)));
	clockTransformation->addTransformation(new Scale(glm::vec3(-1.0f, 1.0f, 1.0f)));
	addObject(new DrawableObject(clockModel, clockShader, clockTransformation));
}
