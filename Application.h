/**
 * @file Application.h
 * @author Adam Hrcek
 * @login HRC0018
 */

#pragma once
#include <vector>
#include <glad/gl.h>
#include <GLFW/glfw3.h>

#include "Controller.h"

class ShaderProgram;
class Scene;

class Application
{
public:
	void initialization();
	void createShaders();
	void createModels();
	void run();

private:
	GLFWwindow* window = nullptr;

	ShaderProgram* basicShader = nullptr;
	ShaderProgram* normalShader = nullptr;
	ShaderProgram* groundShader = nullptr;
	ShaderProgram* treeShader = nullptr;
	ShaderProgram* bushShader = nullptr;
	ShaderProgram* clockShader = nullptr;

	std::vector<Scene*> scenes;
	Controller* controller = nullptr;

	static void error_callback(int error, const char* description);
	static void key_callback(GLFWwindow* window, int key, int scancode, int action, int mods);
	static void cursor_position_callback(GLFWwindow* window, double x, double y);
	static void framebuffer_size_callback(GLFWwindow* window, int width, int height);
};
