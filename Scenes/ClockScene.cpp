#include "Scenes/ClockScene.h"
#include "Rendering/DrawableObject.h"
#include "Transformations/TransformationFactory.h"
#include "Transformations/Scale.h"

ClockScene::ClockScene(const ResourceManager& resources)
{
    const Model* clockModel = resources.getModel("clock");
    const ShaderProgram* basic = resources.getShaderProgram("basic");
    addObject(new DrawableObject(clockModel, basic, new Scale(0.6f)));
}