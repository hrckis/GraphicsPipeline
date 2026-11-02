#pragma once
#include "Scenes/Scene.h"

class Model;
class ShaderProgram;

class TextureScene : public Scene {
public:
	TextureScene(const Model* plainModel, ShaderProgram* textureShader);
};
