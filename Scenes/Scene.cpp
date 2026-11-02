/**
 * @file Scene.cpp
 * @author Adam Hrcek
 * @login HRC0018
 */

#include "Scene.h"
#include "DrawableObject.h"
#include "ShaderProgram.h"

Scene::~Scene()
{
	for (DrawableObject* object : objects)
		delete object;
}

void Scene::addObject(DrawableObject* object)
{
	objects.push_back(object);
}

void Scene::addShaderProgram(ShaderProgram* shaderProgram)
{
	shaderPrograms.push_back(shaderProgram);
}

void Scene::activate()
{
	for (ShaderProgram* shaderProgram : shaderPrograms)
	{
		camera.attach(shaderProgram);
		light.attach(shaderProgram);
	}

	camera.notifyObservers();
	light.notifyObservers();
}

void Scene::deactivate()
{
	for (ShaderProgram* shaderProgram : shaderPrograms)
	{
		camera.detach(shaderProgram);
		light.detach(shaderProgram);
	}
}

void Scene::draw() const
{
	for (DrawableObject* object : objects)
	{
		object->draw();
	}
}

Camera& Scene::getCamera()
{
	return camera;
}

Light& Scene::getLight()
{
	return light;
}
