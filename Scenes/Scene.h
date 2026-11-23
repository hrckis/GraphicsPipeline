/**
 * @file Scene.h
 * @author Adam Hrcek
 * @login HRC0018
 */

#pragma once

#include <vector>

#include "Camera.h"

class DrawableObject;
class ShaderProgram;
class Skybox;
class Light;

class Scene {
public:
	Scene();
	virtual ~Scene();

	Scene(const Scene&) = delete;
	Scene& operator=(const Scene&) = delete;

	void addObject(DrawableObject* object);
	void addShaderProgram(ShaderProgram* shaderProgram);
	void addLight(Light* light);
	void setAmbient(const glm::vec3& ambient);
	void toggleFlashlight();
	void setSkybox(Skybox* skybox);
	void select(int id);
	virtual void placeModel(const glm::vec3& position, int id) {}
	virtual void addMovingModel(const glm::vec3& a, const glm::vec3& b) {}

	void activate();
	void deactivate();

	void update();

	void draw() const;

	Camera& getCamera();

protected:
	void addMovingObject(DrawableObject* object);
	virtual void onMovingObjectRemoved(DrawableObject* object) {}

private:
	void removeObject(DrawableObject* object);

	std::vector<DrawableObject*> objects;
	std::vector<DrawableObject*> movingObjects;
	std::vector<ShaderProgram*> shaderPrograms;
	std::vector<Light*> lights;
	Light* flashlight = nullptr;
	bool flashlightOn = false;
	glm::vec3 ambient = glm::vec3(0.1f);
	Skybox* skybox = nullptr;
	DrawableObject* selected = nullptr;
	int nextID = 1;
	Camera camera;
};
