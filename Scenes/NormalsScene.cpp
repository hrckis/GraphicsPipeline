/**
 * @file NormalsScene.cpp
 * @author Adam Hrcek
 * @login HRC0018
 */

#include "Scenes/NormalsScene.h"
#include "DrawableObject.h"
#include "Transformations/TransformationComposite.h"
#include "Transformations/Translation.h"
#include "Transformations/Rotation.h"
#include "Transformations/Scale.h"
#include "Lights/Light.h"
#include <glm/gtc/constants.hpp>

NormalsScene::NormalsScene(const Model* sphereModel, const Model* loginModel,
	ShaderProgram* normalNoneShader, ShaderProgram* normalModelShader, ShaderProgram* phongShader, ShaderProgram* loginShader)
{
	addShaderProgram(normalNoneShader);
	addShaderProgram(normalModelShader);
	addShaderProgram(phongShader);
	addShaderProgram(loginShader);

	getCamera().setPosition(glm::vec3(0.0f, 0.0f, 2.0f));

	addLight(new Light(LightType::Point));

	TransformationComposite* topTransformation = new TransformationComposite();
	topTransformation->addTransformation(new Translation(glm::vec3(0.0f, 0.75f, 0.0f)));
	topTransformation->addTransformation(new Rotation(-glm::half_pi<float>(), glm::vec3(0.0f, 1.0f, 0.0f)));
	topTransformation->addTransformation(new Scale(glm::vec3(0.6f, 0.3f, 0.3f)));
	addObject(new DrawableObject(sphereModel, normalModelShader, topTransformation));

	TransformationComposite* leftTransformation = new TransformationComposite();
	leftTransformation->addTransformation(new Translation(glm::vec3(-0.75f, 0.0f, 0.0f)));
	leftTransformation->addTransformation(new Rotation(-glm::half_pi<float>(), glm::vec3(0.0f, 1.0f, 0.0f)));
	leftTransformation->addTransformation(new Scale(0.3f));
	addObject(new DrawableObject(sphereModel, normalNoneShader, leftTransformation));

	TransformationComposite* rightTransformation = new TransformationComposite();
	rightTransformation->addTransformation(new Translation(glm::vec3(0.75f, 0.0f, 0.0f)));
	rightTransformation->addTransformation(new Rotation(-glm::half_pi<float>(), glm::vec3(0.0f, 1.0f, 0.0f)));
	rightTransformation->addTransformation(new Scale(0.3f));
	addObject(new DrawableObject(sphereModel, phongShader, rightTransformation));

	TransformationComposite* bottomTransformation = new TransformationComposite();
	bottomTransformation->addTransformation(new Translation(glm::vec3(0.0f, -0.75f, 0.0f)));
	bottomTransformation->addTransformation(new Rotation(-glm::half_pi<float>(), glm::vec3(0.0f, 1.0f, 0.0f)));
	bottomTransformation->addTransformation(new Scale(0.3f));
	addObject(new DrawableObject(sphereModel, phongShader, bottomTransformation));

	TransformationComposite* loginTransformation = new TransformationComposite();
	loginTransformation->addTransformation(new Translation(glm::vec3(0.0f, 0.0f, -1.0f)));
	loginTransformation->addTransformation(new Scale(0.25f));
	addObject(new DrawableObject(loginModel, loginShader, loginTransformation));
}
