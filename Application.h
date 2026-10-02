#pragma once

#include <glad/gl.h>
#include <GLFW/glfw3.h>

#include <vector>

#include "ShaderProgram.h"
#include "Model.h"
#include "Transformation.h"
#include "Scene.h"

class Application
{
public:
	void initialization();
	void createShaders();
	void createModels();
	void run();

private:
	//Pointer to the GLFW window
	GLFWwindow* window;

	std::vector<ShaderProgram*> shaderPrograms;
	std::vector<Model*> models;
	std::vector<Scene*> scenes;

	int activeScene = 0;
	int selectedObject = 0;

	static void error_callback(int error, const char* description);
	static void key_callback(GLFWwindow* window, int key, int scancode, int action, int mods);
};