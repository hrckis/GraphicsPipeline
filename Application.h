#pragma once

#include <glad/gl.h>
#include <GLFW/glfw3.h>

#include <vector>

#include "ShaderProgram.h"
#include "Model.h"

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

	static void error_callback(int error, const char* description);
	static void key_callback(GLFWwindow* window, int key, int scancode, int action, int mods);
};