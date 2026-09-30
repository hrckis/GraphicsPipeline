#include "Scene.h"
#include "DrawableObject.h"

void Scene::addObject(DrawableObject* object)
{
	objects.push_back(object);
}

void Scene::draw() const
{
	for (DrawableObject* object : objects)
		object->draw();
}

int Scene::getObjectCount() const
{
	return (int)objects.size();
}

DrawableObject* Scene::getObject(int index) const
{
	return objects[index];
}