#pragma once

#include <vector>

class DrawableObject;

class Scene {
public:
	virtual ~Scene() = default;

	void addObject(DrawableObject* object);
	void draw() const;

	int getObjectCount() const;
	DrawableObject* getObject(int index) const;

	void update(float deltaTime);

private:
	std::vector<DrawableObject*> objects;
};
