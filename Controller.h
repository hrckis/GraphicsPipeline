/**
 * @file Controller.h
 * @author Adam Hrcek
 * @login HRC0018
 */

#pragma once
#include <vector>

struct GLFWwindow;
class Scene;

class Controller
{
public:
	Controller(GLFWwindow* window, std::vector<Scene*>& scenes);

	void update(float deltaTime);
	void onKey(int key, int action);
	void onCursorMove(double x, double y);
	void resize(int width, int height);
	bool setActiveScene(int index);

	Scene& getActiveScene() const;

private:
	GLFWwindow* window;
	std::vector<Scene*>& scenes;
	int activeScene = 0;

	double lastX = 0.0;
	double lastY = 0.0;
};
