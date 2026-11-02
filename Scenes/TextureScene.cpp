#include "Scenes/TextureScene.h"
#include "DrawableObject.h"
#include "Transformations/TransformationComposite.h"
#include "Transformations/Rotation.h"
#include "Transformations/DynamicRotation.h"
#include <glm/gtc/constants.hpp>

TextureScene::TextureScene(const Model* plainModel, ShaderProgram* textureShader)
{
	addShaderProgram(textureShader);

	getCamera().setPosition(glm::vec3(0.0f, 0.0f, 3.0f));

	TransformationComposite* plainTransformation = new TransformationComposite();
	plainTransformation->addTransformation(new DynamicRotation(2.0f, glm::vec3(-1.0f, 0.0f, 0.0f)));
	addObject(new DrawableObject(plainModel, textureShader, plainTransformation));
}
