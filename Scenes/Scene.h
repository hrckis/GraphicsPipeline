/**
 * @file Scene.h
 * @author Adam Hrcek
 * @login HRC0018
 */

#pragma once

#include <vector>

#include "Camera.h"
#include "Light.h"

class DrawableObject;
class ShaderProgram;

class Scene {
public:
	Scene() = default;
	virtual ~Scene();

	Scene(const Scene&) = delete;
	Scene& operator=(const Scene&) = delete;

	void addObject(DrawableObject* object);
	void addShaderProgram(ShaderProgram* shaderProgram);

	void activate();
	void deactivate();

	void draw() const;

	Camera& getCamera();
	Light& getLight();

private:
	std::vector<DrawableObject*> objects;
	std::vector<ShaderProgram*> shaderPrograms;
	Camera camera;
	Light light;
};
