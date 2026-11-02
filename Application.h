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
class Model;
class Scene;

struct ShaderPrograms
{
	ShaderProgram* basic = nullptr;
	ShaderProgram* login = nullptr;
	ShaderProgram* lightSource = nullptr;
	ShaderProgram* ground = nullptr;
	ShaderProgram* tree = nullptr;
	ShaderProgram* bush = nullptr;
	ShaderProgram* clock = nullptr;
	ShaderProgram* constant = nullptr;
	ShaderProgram* lambert = nullptr;
	ShaderProgram* phong = nullptr;
	ShaderProgram* blinn = nullptr;
	ShaderProgram* sun = nullptr;
	ShaderProgram* planetPhong = nullptr;
	ShaderProgram* planetBlinn = nullptr;
	ShaderProgram* normalModel = nullptr;
	ShaderProgram* normalNone = nullptr;
	ShaderProgram* phongNoCheck = nullptr;
	ShaderProgram* texture = nullptr;
};

struct Models
{
	Model* triangle = nullptr;
	Model* tree = nullptr;
	Model* bushes = nullptr;
	Model* login = nullptr;
	Model* plain = nullptr;
	Model* moon = nullptr;
	Model* sun = nullptr;
	Model* earth = nullptr;
	Model* clock = nullptr;
	Model* sphere = nullptr;
	Model* spaceStation = nullptr;
	Model* spaceProbe = nullptr;
	Model* astronaut = nullptr;
	Model* plainTexture = nullptr;
};

class Application
{
public:
	void initialization();
	void createShaders();
	void createModels();
	void run();

private:
	GLFWwindow* window = nullptr;
	ShaderPrograms shaders;
	std::vector<Scene*> scenes;
	Controller* controller = nullptr;

	static void error_callback(int error, const char* description);
	static void key_callback(GLFWwindow* window, int key, int scancode, int action, int mods);
	static void cursor_position_callback(GLFWwindow* window, double x, double y);
	static void framebuffer_size_callback(GLFWwindow* window, int width, int height);
};
