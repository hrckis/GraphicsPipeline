/**
 * @file ClassScene.cpp
 * @author Adam Hrcek
 * @login HRC0018
 */

#include "Scenes/ClassScene.h"
#include "DrawableObject.h"
#include "Skybox.h"
#include "Transformations/TransformationComposite.h"
#include "Transformations/Translation.h"
#include "Transformations/Rotation.h"
#include "Transformations/Scale.h"
#include "Lights/Light.h"

#include <glm/gtc/constants.hpp>

ClassScene::ClassScene(const Model* classroomModel, const Model* doorModel, const Model* whiteboardModel, const Model* shrekModel,
	const Model* skyboxModel, const Model* loginModel,
	ShaderProgram* textureLitShader, ShaderProgram* skyboxShader, ShaderProgram* loginShader,
	const Texture* classroomTexture, const Texture* doorTexture, const Texture* whiteboardTexture, const Texture* shrekTexture,
	const CubeMap* skyboxCubeMap)
{
	addShaderProgram(textureLitShader);
	addShaderProgram(skyboxShader);
	addShaderProgram(loginShader);

	getCamera().setPosition(glm::vec3(3.3f, 1.7f, 3.7f));
	getCamera().rotate(0.0f, -glm::half_pi<float>());

	Light* light = new Light(LightType::Point);
	light->setPosition(glm::vec3(0.0f, 2.9f, 3.7f));
	addLight(light);

	setSkybox(new Skybox(skyboxModel, skyboxShader, skyboxCubeMap));

	addObject(new DrawableObject(classroomModel, textureLitShader, new TransformationComposite(), classroomTexture));
	addObject(new DrawableObject(doorModel, textureLitShader, new Translation(glm::vec3(-2.43f, 0.0f, 7.75f)), doorTexture));

	TransformationComposite* whiteboardTransformation = new TransformationComposite();
	whiteboardTransformation->addTransformation(new Translation(glm::vec3(-3.7, 0.0f, 3.7f)));
	whiteboardTransformation->addTransformation(new Rotation(-0.02f, glm::vec3(0.0f, 1.0f, 0.0f)));
	addObject(new DrawableObject(whiteboardModel, textureLitShader, whiteboardTransformation, whiteboardTexture));

	TransformationComposite* shrekTransformation = new TransformationComposite();
	shrekTransformation->addTransformation(new Translation(glm::vec3(-1.5f, 0.0f, 5.6f)));
	shrekTransformation->addTransformation(new Rotation(glm::half_pi<float>(), glm::vec3(0.0f, 1.0f, 0.0f)));
	addObject(new DrawableObject(shrekModel, textureLitShader, shrekTransformation, shrekTexture));

	TransformationComposite* loginTransformation = new TransformationComposite();
	loginTransformation->addTransformation(new Translation(glm::vec3(-3.8f, 2.6f, 3.7f)));
	loginTransformation->addTransformation(new Rotation(glm::half_pi<float>(), glm::vec3(0.0f, 1.0f, 0.0f)));
	loginTransformation->addTransformation(new Scale(0.5f));
	addObject(new DrawableObject(loginModel, loginShader, loginTransformation));
}
