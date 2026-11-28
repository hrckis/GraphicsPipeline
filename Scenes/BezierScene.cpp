/**
 * @file BezierScene.cpp
 * @author Adam Hrcek
 * @login HRC0018
 */

#include "Scenes/BezierScene.h"
#include "DrawableObject.h"
#include "Skybox.h"
#include "Transformations/TransformationComposite.h"
#include "Transformations/Translation.h"
#include "Transformations/Scale.h"
#include "Transformations/BezierMovement.h"
#include "Lights/Light.h"
#include <vector>

BezierScene::BezierScene(const Model* carModel, const Model* wallModel, const Model* plainModel, const Model* skyboxModel, const Model* loginModel,
	ShaderProgram* textureLitShader, ShaderProgram* groundShader, ShaderProgram* skyboxShader, ShaderProgram* loginShader,
	const Texture* carTexture, const Texture* wallTexture, const Texture* grassTexture, const CubeMap* skyboxCubeMap)
{
	addShaderProgram(textureLitShader);
	addShaderProgram(groundShader);
	addShaderProgram(skyboxShader);
	addShaderProgram(loginShader);

	getCamera().setPosition(glm::vec3(0.0f, 18.0f, 28.0f));
	getCamera().rotate(0.6f, 0.0f);

	Light* sun = new Light(LightType::Directional);
	sun->setDirection(glm::vec3(-0.4f, -1.0f, -0.8f));
	addLight(sun);

	setSkybox(new Skybox(skyboxModel, skyboxShader, skyboxCubeMap));

	addObject(new DrawableObject(plainModel, groundShader, new Scale(glm::vec3(45.0f, 1.0f, 45.0f)), grassTexture));

	addObject(new DrawableObject(wallModel, textureLitShader, new Translation(glm::vec3(-9.0f, 0.0f, 0.0f)), wallTexture));
	addObject(new DrawableObject(wallModel, textureLitShader, new Translation(glm::vec3(9.0f, 0.0f, 0.0f)), wallTexture));
	addObject(new DrawableObject(wallModel, textureLitShader, new Translation(glm::vec3(0.0f, 0.0f, -8.5f)), wallTexture));
	addObject(new DrawableObject(wallModel, textureLitShader, new Translation(glm::vec3(0.0f, 0.0f, 8.5f)), wallTexture));

	// C1 (P3 - P2 = Q1 - Q0).
	std::vector<glm::vec3> path = {
		glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(8.485f, 0.0f, -8.485f), glm::vec3(18.0f, 0.0f, -10.0f), 
		glm::vec3(18.0f, 0.0f, 0.0f), glm::vec3(18.0f, 0.0f, 10.0f), glm::vec3(8.485f, 0.0f, 8.485f),      
		glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(-8.485f, 0.0f, -8.485f), glm::vec3(-18.0f, 0.0f, -10.0f),  
		glm::vec3(-18.0f, 0.0f, 0.0f), glm::vec3(-18.0f, 0.0f, 10.0f), glm::vec3(-8.485f, 0.0f, 8.485f), 
		glm::vec3(0.0f, 0.0f, 0.0f)
	};

	TransformationComposite* carTransformation = new TransformationComposite();
	carTransformation->addTransformation(new BezierMovement(path, 0.4f));
	carTransformation->addTransformation(new Scale(0.011f));
	addObject(new DrawableObject(carModel, textureLitShader, carTransformation, carTexture));

	TransformationComposite* loginTransformation = new TransformationComposite();
	loginTransformation->addTransformation(new Translation(glm::vec3(0.0f, 8.0f, -26.0f)));
	loginTransformation->addTransformation(new Scale(4.0f));
	addObject(new DrawableObject(loginModel, loginShader, loginTransformation));
}
