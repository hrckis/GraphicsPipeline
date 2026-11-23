/**
 * @file Application.h
 * @author Adam Hrcek
 * @login HRC0018
 */

#pragma once
#include <vector>
#include <glad/gl.h>
#include <GLFW/glfw3.h>
#include <glm/vec3.hpp>

class ShaderProgram;
class Scene;

class Application
{
public:
	void initialization();
	void createScenes();
	void run();

private:
	GLFWwindow* window = nullptr;
	ShaderProgram* clockShader = nullptr;
	std::vector<Scene*> scenes;
	int activeScene = 0;
	double lastX = 0.0;
	double lastY = 0.0;

	enum class Mode { Select, Insert, Path };
	Mode mode = Mode::Select;
	bool hasPathStart = false;
	glm::vec3 pathStart = glm::vec3(0.0f);

	void update(float deltaTime);
	void onKey(int key, int action);
	void onCursorMove(double x, double y);
	void resize(int width, int height);
	void onMouseButton(int button, int action);
	bool setActiveScene(int index);
	Scene& getActiveScene() const;

	static void error_callback(int error, const char* description);
	static void key_callback(GLFWwindow* window, int key, int scancode, int action, int mods);
	static void cursor_position_callback(GLFWwindow* window, double x, double y);
	static void framebuffer_size_callback(GLFWwindow* window, int width, int height);
	static void mouse_button_callback(GLFWwindow* window, int button, int action, int mods);
};
