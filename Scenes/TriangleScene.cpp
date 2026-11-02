/**
 * @file TriangleScene.cpp
 * @author Adam Hrcek
 * @login HRC0018
 */

#include "Scenes/TriangleScene.h"
#include "DrawableObject.h"
#include "Transformations/Translation.h"
#include "Transformations/Rotation.h"
#include "Transformations/Scale.h"
#include "Transformations/TransformationComposite.h"
#include <glm/trigonometric.hpp>

TriangleScene::TriangleScene(const Model* triangleModel, const Model* loginModel, ShaderProgram* basic, ShaderProgram* loginShader)
{
    addShaderProgram(basic);
    addShaderProgram(loginShader);
    getCamera().setPosition(glm::vec3(0.0f, 0.0f, 1.75f));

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

    TransformationComposite* loginTransformation = new TransformationComposite();
    loginTransformation->addTransformation(new Translation(glm::vec3(0.0f, -0.6f, -0.5f)));
    loginTransformation->addTransformation(new Scale(0.4f));
    addObject(new DrawableObject(loginModel, loginShader, loginTransformation));
}