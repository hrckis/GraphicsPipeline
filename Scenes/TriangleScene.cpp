#include "Scenes/TriangleScene.h"
#include "Rendering/DrawableObject.h"
#include "Transformations/Translation.h"
#include "Transformations/Rotation.h"
#include "Transformations/Scale.h"
#include "Transformations/TransformationComposite.h"
#include <glm/trigonometric.hpp>

TriangleScene::TriangleScene(const ResourceManager& resources)
{
    const Model* triangleModel = resources.getModel("triangle");
    const ShaderProgram* basic = resources.getShaderProgram("basic");
    addObject(new DrawableObject(triangleModel, basic, new Scale(0.4f)));

    // T * R * S
    TransformationComposite* transformationA = new TransformationComposite();
    transformationA->addTransformation(new Translation(glm::vec3(0.5f, 0.0f, 0.0f)));
    transformationA->addTransformation(new Rotation(glm::radians(90.0f), glm::vec3(0.0f, 0.0f, 1.0f)));
    transformationA->addTransformation(new Scale(0.4f));
    addObject(new DrawableObject(triangleModel, basic, transformationA));

    // R * T * S
    TransformationComposite* transformationB = new TransformationComposite();
    transformationB->addTransformation(new Rotation(glm::radians(90.0f), glm::vec3(0.0f, 0.0f, 1.0f)));
    transformationB->addTransformation(new Translation(glm::vec3(0.5f, 0.0f, 0.0f)));
    transformationB->addTransformation(new Scale(0.4f));
    addObject(new DrawableObject(triangleModel, basic, transformationB));
}