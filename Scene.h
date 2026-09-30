#pragma once

#include <vector>

class DrawableObject;

class Scene {
public:
	void addObject(DrawableObject* object);
	void draw() const;

	int getObjectCount() const;
	DrawableObject* getObject(int index) const;
private:
	std::vector<DrawableObject*> objects;
};
