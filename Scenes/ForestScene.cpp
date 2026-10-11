#include "Scenes/ForestScene.h"
#include "Rendering/DrawableObject.h"
#include "Transformations/TransformationFactory.h"
#include <random>

ForestScene::ForestScene(const ResourceManager& resources)
{
	const Model* treeModel = resources.getModel("tree");
	const Model* bushesModel = resources.getModel("bushes");
	const ShaderProgram* green = resources.getShaderProgram("green");

	std::mt19937 generator(2);

	std::uniform_real_distribution<float> posX(-0.9f, 0.9f);
	std::uniform_real_distribution<float> posY(-0.9f, 0.3f);
	std::uniform_real_distribution<float> posZ(0.0f, 6.0f);
	std::uniform_real_distribution<float> treeScale(0.04f, 0.08f);
	std::uniform_real_distribution<float> bushScale(0.3f, 0.6f);

	for (int i = 0; i < 20; i++)
	{
		float x = posX(generator);
		float y = posY(generator);
		glm::vec3 rotation(0.0f, posZ(generator), 0.0f);

		addObject(new DrawableObject(treeModel, green,
			createTransformation(glm::vec3(x, y, y), treeScale(generator), rotation)));
	}

	for (int i = 0; i < 20; i++)
	{
		float x = posX(generator);
		float y = posY(generator);

		addObject(new DrawableObject(bushesModel, green,
			createTransformation(glm::vec3(x, y, y), bushScale(generator), glm::vec3(0.0f))));
	}
}