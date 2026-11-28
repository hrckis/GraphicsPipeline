/**
 * @file SolarSystemScene.cpp
 * @author Adam Hrcek
 * @login HRC0018
 */

#include "Scenes/SolarSystemScene.h"
#include "DrawableObject.h"
#include "Transformations/TransformationComposite.h"
#include "Transformations/Translation.h"
#include "Transformations/Rotation.h"
#include "Transformations/DynamicRotation.h"
#include "Transformations/Scale.h"
#include "Lights/Light.h"
#include <glm/trigonometric.hpp>

SolarSystemScene::SolarSystemScene(const Model* sunModel, const Model* earthModel, const Model* moonModel,
	const Model* spaceStationModel, const Model* spaceProbeModel, const Model* astronautModel, const Model* loginModel,
	ShaderProgram* sunShader, ShaderProgram* planetPhongShader, ShaderProgram* planetBlinnShader, ShaderProgram* loginShader)
{
	addShaderProgram(sunShader);
	addShaderProgram(planetPhongShader);
	addShaderProgram(planetBlinnShader);
	addShaderProgram(loginShader);

	getCamera().setPosition(glm::vec3(0.0f, 0.8f, 1.4f));
	getCamera().rotate(0.5f, 0.0f);

	addLight(new Light(LightType::Point));

	TransformationComposite* sunTransformation = new TransformationComposite();
	sunTransformation->addTransformation(new DynamicRotation(0.2f, glm::vec3(0.0f, 1.0f, 0.0f)));
	sunTransformation->addTransformation(new Scale(0.25f));
	addObject(new DrawableObject(sunModel, sunShader, sunTransformation));

	TransformationComposite* earthTransformation = new TransformationComposite();
	earthTransformation->addTransformation(new DynamicRotation(0.5f, glm::vec3(0.0f, 1.0f, 0.0f)));
	earthTransformation->addTransformation(new Translation(glm::vec3(0.6f, 0.0f, 0.0f)));
	earthTransformation->addTransformation(new DynamicRotation(1.0f, glm::vec3(0.0f, 1.0f, 0.0f)));
	earthTransformation->addTransformation(new Scale(0.08f));
	addObject(new DrawableObject(earthModel, planetPhongShader, earthTransformation));

	TransformationComposite* moonTransformation = new TransformationComposite();
	moonTransformation->addTransformation(new DynamicRotation(0.5f, glm::vec3(0.0f, 1.0f, 0.0f)));
	moonTransformation->addTransformation(new Translation(glm::vec3(0.6f, 0.0f, 0.0f)));
	moonTransformation->addTransformation(new DynamicRotation(2.0f, glm::vec3(0.0f, 1.0f, 0.0f)));
	moonTransformation->addTransformation(new Translation(glm::vec3(0.15f, 0.0f, 0.0f)));
	moonTransformation->addTransformation(new Scale(0.03f));
	addObject(new DrawableObject(moonModel, planetBlinnShader, moonTransformation));

	TransformationComposite* stationTransformation = new TransformationComposite();
	stationTransformation->addTransformation(new DynamicRotation(0.5f, glm::vec3(0.0f, 1.0f, 0.0f)));
	stationTransformation->addTransformation(new Translation(glm::vec3(0.6f, 0.0f, 0.0f)));
	stationTransformation->addTransformation(new Rotation(glm::radians(50.f), glm::vec3(0.0f, 0.0f, 1.0f)));
	stationTransformation->addTransformation(new DynamicRotation(3.0f, glm::vec3(0.0f, 1.0f, 0.0f)));
	stationTransformation->addTransformation(new Translation(glm::vec3(0.1f, 0.0f, 0.0f)));
	stationTransformation->addTransformation(new Scale(0.025f));
	addObject(new DrawableObject(spaceStationModel, planetPhongShader, stationTransformation));

	TransformationComposite* probeTransformation = new TransformationComposite();
	probeTransformation->addTransformation(new Rotation(glm::radians(10.0f), glm::vec3(0.0f, 0.0f, 1.0f)));
	probeTransformation->addTransformation(new DynamicRotation(0.3f, glm::vec3(0.0f, 1.0f, 0.0f)));
	probeTransformation->addTransformation(new Translation(glm::vec3(0.9f, 0.0f, 0.0f)));
	probeTransformation->addTransformation(new DynamicRotation(0.8f, glm::vec3(0.0f, 1.0f, 0.0f)));
	probeTransformation->addTransformation(new Scale(0.1f));
	addObject(new DrawableObject(spaceProbeModel, planetBlinnShader, probeTransformation));

	TransformationComposite* astronautTransformation = new TransformationComposite();
	astronautTransformation->addTransformation(new DynamicRotation(0.4f, glm::vec3(0.0f, 1.0f, 0.0f)));
	astronautTransformation->addTransformation(new Translation(glm::vec3(0.0f, -0.06f, 1.3f)));
	astronautTransformation->addTransformation(new DynamicRotation(1.0f, glm::vec3(1.0f, 0.0f, 0.0f)));
	astronautTransformation->addTransformation(new Scale(0.05f));
	addObject(new DrawableObject(astronautModel, planetPhongShader, astronautTransformation));

	TransformationComposite* loginTransformation = new TransformationComposite();
	loginTransformation->addTransformation(new Translation(glm::vec3(0.0f, 0.4f, -1.2f)));
	loginTransformation->addTransformation(new Scale(0.3f));
	addObject(new DrawableObject(loginModel, loginShader, loginTransformation));
}