/**
 * @file BallsScene.cpp
 * @author Adam Hrcek
 * @login HRC0018
 */

#include "Scenes/BallsScene.h"
#include "DrawableObject.h"
#include "Transformations/TransformationComposite.h"
#include "Transformations/Translation.h"
#include "Transformations/Scale.h"
#include "Transformations/DynamicRotation.h"
#include "Lights/Light.h"

BallsScene::BallsScene(const Model* sphereModel, const Model* loginModel, ShaderProgram* constantShader, ShaderProgram* lambertShader,
	ShaderProgram* phongShader, ShaderProgram* blinnShader, ShaderProgram* loginShader)
{
	addShaderProgram(constantShader);
	addShaderProgram(lambertShader);
	addShaderProgram(phongShader);
	addShaderProgram(blinnShader);
	addShaderProgram(loginShader);

	getCamera().setPosition(glm::vec3(0.0f, 0.0f, 2.0f));

	addLight(new Light(LightType::Point));

	TransformationComposite* sphereTransformation1 = new TransformationComposite();
	sphereTransformation1->addTransformation(new Translation(glm::vec3(0.0f, 0.75f, 0.0f)));
	sphereTransformation1->addTransformation(new Scale(0.3f));
	addObject(new DrawableObject(sphereModel, constantShader, sphereTransformation1));

	TransformationComposite* sphereTransformation2 = new TransformationComposite();
	sphereTransformation2->addTransformation(new Translation(glm::vec3(-0.75f, 0.0f, 0.0f)));
	sphereTransformation2->addTransformation(new Scale(0.3f));
	addObject(new DrawableObject(sphereModel, lambertShader, sphereTransformation2));

	TransformationComposite* sphereTransformation3 = new TransformationComposite();
	sphereTransformation3->addTransformation(new Translation(glm::vec3(0.75f, 0.0f, 0.0f)));
	sphereTransformation3->addTransformation(new DynamicRotation(1.0f, glm::vec3(0.0f, 0.0f, 1.0f)));
	sphereTransformation3->addTransformation(new Scale(0.3f));
	addObject(new DrawableObject(sphereModel, phongShader, sphereTransformation3));

	TransformationComposite* sphereTransformation4 = new TransformationComposite();
	sphereTransformation4->addTransformation(new Translation(glm::vec3(0.0f, -0.75f, 0.0f)));
	sphereTransformation4->addTransformation(new Scale(0.3f));
	addObject(new DrawableObject(sphereModel, blinnShader, sphereTransformation4));

	TransformationComposite* loginTransformation = new TransformationComposite();
	loginTransformation->addTransformation(new Translation(glm::vec3(0.0f, 0.0f, -1.0f)));
	loginTransformation->addTransformation(new Scale(0.25f));
	addObject(new DrawableObject(loginModel, loginShader, loginTransformation));
}
