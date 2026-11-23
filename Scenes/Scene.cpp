/**
 * @file Scene.cpp
 * @author Adam Hrcek
 * @login HRC0018
 */

#include "Scene.h"
#include "DrawableObject.h"
#include "ShaderProgram.h"
#include "Skybox.h"
#include "Lights/Light.h"
#include <algorithm>
#include <cstdio>

Scene::Scene()
{
	flashlight = new Light(LightType::Spot);
	flashlight->setCone(14.0f, 12.0f);
	flashlight->setColor(glm::vec3(0.0f));
	addLight(flashlight);
}

Scene::~Scene()
{
	for (DrawableObject* object : objects)
		delete object;
	for (Light* light : lights)
		delete light;
	delete skybox;
}

void Scene::addObject(DrawableObject* object)
{
	object->setID(nextID++);
	objects.push_back(object);
}

void Scene::select(int id)
{
	selected = nullptr;
	for (DrawableObject* object : objects)
	{
		if (object->getID() == id)
			selected = object;
	}

	if (!selected)
	{
		printf("Nothing selected\n");
		return;
	}

	printf("Selected object %d\n", id);

	if (std::find(movingObjects.begin(), movingObjects.end(), selected) != movingObjects.end())
	{
		onMovingObjectRemoved(selected);
		removeObject(selected);
		selected = nullptr;
		printf("Moving object %d removed\n", id);
	}
}

void Scene::addMovingObject(DrawableObject* object)
{
	addObject(object);
	movingObjects.push_back(object);
}

void Scene::removeObject(DrawableObject* object)
{
	std::erase(objects, object);
	std::erase(movingObjects, object);
	delete object;
}

void Scene::addShaderProgram(ShaderProgram* shaderProgram)
{
	shaderPrograms.push_back(shaderProgram);
}

void Scene::addLight(Light* light)
{
	light->setIndex((int)lights.size());
	lights.push_back(light);
}

void Scene::setAmbient(const glm::vec3& ambient)
{
	this->ambient = ambient;
}

void Scene::toggleFlashlight()
{
	flashlightOn = !flashlightOn;
	flashlight->setColor(flashlightOn ? glm::vec3(1.0f) : glm::vec3(0.0f));
}

void Scene::setSkybox(Skybox* skybox)
{
	this->skybox = skybox;
}

void Scene::activate()
{
	for (ShaderProgram* shaderProgram : shaderPrograms)
	{
		camera.attach(shaderProgram);
		for (Light* light : lights)
			light->attach(shaderProgram);
		shaderProgram->setNumberOfLights((int)lights.size());
		shaderProgram->setAmbient(ambient);
	}

	camera.notifyObservers();
	for (Light* light : lights)
		light->notifyObservers();
}

void Scene::deactivate()
{
	for (ShaderProgram* shaderProgram : shaderPrograms)
	{
		camera.detach(shaderProgram);
		for (Light* light : lights)
			light->detach(shaderProgram);
	}
}

void Scene::update()
{
	flashlight->setPosition(camera.getPosition());
	flashlight->setDirection(camera.getTarget());

	for (Light* light : lights)
		light->notifyObservers();
}

void Scene::draw() const
{
	if (skybox)
	{
		glStencilFunc(GL_ALWAYS, 0, 0xFF);
		skybox->draw();
		glClear(GL_DEPTH_BUFFER_BIT);
	}

	for (DrawableObject* object : objects)
	{
		glStencilFunc(GL_ALWAYS, object->getID(), 0xFF);
		object->draw();
	}
}

Camera& Scene::getCamera()
{
	return camera;
}
