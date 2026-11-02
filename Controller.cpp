/**
 * @file Controller.cpp
 * @author Adam Hrcek
 * @login HRC0018
 */

#include "Controller.h"

#include <stdio.h>
#include <glad/gl.h>
#include <GLFW/glfw3.h>

#include "Scenes/Scene.h"
#include "Camera.h"

Controller::Controller(GLFWwindow* window, std::vector<Scene*>& scenes)
	: window(window), scenes(scenes)
{
}

void Controller::update(float deltaTime)
{
	const float speed = 5.0f;
	Camera& camera = getActiveScene().getCamera();
	float distance = speed * deltaTime;

	if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) camera.moveForward(distance);
	if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) camera.moveForward(-distance);
	if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) camera.moveRight(distance);
	if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) camera.moveRight(-distance);
}

void Controller::onKey(int key, int action)
{
	if (action != GLFW_PRESS)
		return;

	if (key == GLFW_KEY_ESCAPE)
		glfwSetWindowShouldClose(window, GL_TRUE);

	int index;
	if (key >= GLFW_KEY_KP_1 && key <= GLFW_KEY_KP_9)
		index = key - GLFW_KEY_KP_1;
	else
		return;

	if (setActiveScene(index))
		printf("Active scene: %d\n", index + 1);
}

void Controller::onCursorMove(double x, double y)
{
	if (glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_RIGHT) == GLFW_PRESS)
	{
		const float sensitivity = 0.005f;
		float deltaAlpha = (float)(y - lastY) * sensitivity;
		float deltaFi = (float)(x - lastX) * sensitivity;
		getActiveScene().getCamera().rotate(deltaAlpha, deltaFi);
	}

	lastX = x;
	lastY = y;
}

void Controller::resize(int width, int height)
{
	glViewport(0, 0, width, height);

	if (width == 0 || height == 0)
		return;

	for (Scene* scene : scenes) {
		scene->getCamera().setAspectRatio((float)width / (float)height);
	}
}

bool Controller::setActiveScene(int index)
{
	if (index < 0 || index >= (int)scenes.size()) return false;

	getActiveScene().deactivate();
	activeScene = index;
	getActiveScene().activate();
	return true;
}

Scene& Controller::getActiveScene() const
{
	return *scenes[activeScene];
}
