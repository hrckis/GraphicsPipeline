/**
 * @file TerrainScene.h
 * @author Adam Hrcek
 * @login HRC0018
 */

#pragma once
#include "Scenes/Scene.h"

class Model;
class ShaderProgram;
class Texture;
class CubeMap;

class TerrainScene : public Scene {
public:
	TerrainScene(const Model* terrainModel, const Model* treeModel, const Model* skyboxModel, const Model* loginModel, const Model* clockModel,
		ShaderProgram* terrainShader, ShaderProgram* treeShader, ShaderProgram* skyboxShader, ShaderProgram* loginShader, ShaderProgram* clockShader,
		const Texture* grassTexture, const CubeMap* skyboxCubeMap);

	void placeModel(const glm::vec3& position, int id) override;
	void addMovingModel(const glm::vec3& a, const glm::vec3& b) override;

private:
	int terrainID = 0;
	const Model* treeModel;
	ShaderProgram* treeShader;
};
