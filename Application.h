/**
* @file Application.h
*
* @brief Declaration of the Application class.
*
* @author Adam Hrcek
*
* @login HRC0018
*
* @year 2026
*/

#pragma once
#include <glad/gl.h>
#include <GLFW/glfw3.h>
#include <vector>

#include "Rendering/ShaderProgram.h"
#include "Rendering/Model.h"
#include "Transformations/Transformation.h"
#include "Scenes/Scene.h"
#include "ResourceManager.h"

class Application
{
public:
	void initialization();
	void createShaders();
	void createModels();
	void run();

private:
	GLFWwindow* window;

	ResourceManager resources;
	std::vector<Scene*> scenes;

	int activeScene = 0;
	int selectedObject = 0;

	static void error_callback(int error, const char* description);
	static void key_callback(GLFWwindow* window, int key, int scancode, int action, int mods);
};