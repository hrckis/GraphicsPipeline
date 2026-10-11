#include "Scenes/LoginScene.h"
#include "Rendering/DrawableObject.h"
#include "Transformations/TransformationFactory.h"

LoginScene::LoginScene(const ResourceManager& resources)
{
	addObject(new DrawableObject(resources.getModel("login"), resources.getShaderProgram("normal"),
		createTransformation(glm::vec3(0.0f), 0.9f, glm::vec3(0.0f))));
}