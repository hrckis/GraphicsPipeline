/**
 * @file Application.cpp
 * @author Adam Hrcek
 * @login HRC0018
 */

#include <stdio.h>
#include <stdlib.h>
#include <ctime>
#include <glm/gtc/constants.hpp>
#include <glm/ext/matrix_transform.hpp>

#include "Application.h"
#include "Models/tree.h"
#include "Models/bushes.h"
#include "Models/login.h"
#include "Models/triangle.h"
#include "Models/moon.h"
#include "Models/sun.h"
#include "Models/earth.h"
#include "Models/plain.h"
#include "Models/clock.h"
#include "Transformations/TransformationComposite.h"
#include "Transformations/Translation.h"
#include "Transformations/Scale.h"
#include "Scenes/TriangleScene.h"
#include "Scenes/ForestScene.h"
#include "Scenes/LoginScene.h"
#include "Scenes/SolarSystemScene.h"
#include "Scenes/ClockScene.h"
#include "Shader.h"
#include "ShaderProgram.h"
#include "Model.h"
#include "DrawableObject.h"

void Application::error_callback(int error, const char* description)
{
	fputs(description, stderr);
}

void Application::key_callback(GLFWwindow* window, int key, int scancode, int action, int mods)
{
	Application* app = (Application*)glfwGetWindowUserPointer(window);
	app->controller->onKey(key, action);
}

void Application::cursor_position_callback(GLFWwindow* window, double x, double y)
{
	Application* app = (Application*)glfwGetWindowUserPointer(window);
	app->controller->onCursorMove(x, y);
}

void Application::framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
	Application* app = (Application*)glfwGetWindowUserPointer(window);
	app->controller->resize(width, height);
}

void Application::initialization()
{
	glfwSetErrorCallback(error_callback);

	if (!glfwInit())
		exit(EXIT_FAILURE);

	window = glfwCreateWindow(800, 600, "ZPG", NULL, NULL);
	if (!window)
	{
		glfwTerminate();
		exit(EXIT_FAILURE);
	}

	glfwMakeContextCurrent(window);
	glfwSwapInterval(1);

	if (!gladLoadGL((GLADloadfunc)glfwGetProcAddress))
	{
		printf("GLAD initialization failed\n");
		exit(EXIT_FAILURE);
	}

	printf("OpenGL Version: %s\n", glGetString(GL_VERSION));
	printf("Vendor %s\n", glGetString(GL_VENDOR));
	printf("Renderer %s\n", glGetString(GL_RENDERER));
	printf("GLSL %s\n", glGetString(GL_SHADING_LANGUAGE_VERSION));
	int major, minor, revision;
	glfwGetVersion(&major, &minor, &revision);
	printf("Using GLFW %i.%i.%i\n", major, minor, revision);

	controller = new Controller(window, scenes);

	glfwSetWindowUserPointer(window, this);
	glfwSetKeyCallback(window, key_callback);
	glfwSetCursorPosCallback(window, cursor_position_callback);
	glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

	glEnable(GL_DEPTH_TEST);
}

void Application::createShaders()
{
	Shader transformVertex(GL_VERTEX_SHADER, "Shaders/transform.vert");
	Shader hudVertex(GL_VERTEX_SHADER, "Shaders/hud.vert");
	Shader treeVertex(GL_VERTEX_SHADER, "Shaders/tree.vert");
	Shader bushVertex(GL_VERTEX_SHADER, "Shaders/bush.vert");
	Shader clockVertex(GL_VERTEX_SHADER, "Shaders/clock.vert");
	Shader basicFragment(GL_FRAGMENT_SHADER, "Shaders/basic.frag");
	Shader normalFragment(GL_FRAGMENT_SHADER, "Shaders/normal.frag");
	Shader groundFragment(GL_FRAGMENT_SHADER, "Shaders/ground.frag");
	Shader shadedFragment(GL_FRAGMENT_SHADER, "Shaders/shaded.frag");

	basicShader = new ShaderProgram(transformVertex, basicFragment);
	normalShader = new ShaderProgram(hudVertex, normalFragment);
	groundShader = new ShaderProgram(transformVertex, groundFragment);
	treeShader = new ShaderProgram(treeVertex, shadedFragment);
	bushShader = new ShaderProgram(bushVertex, shadedFragment);
	clockShader = new ShaderProgram(clockVertex, basicFragment);
}

void Application::createModels()
{
	Model* triangleModel = new Model(triangle, sizeof(triangle));
	Model* treeModel = new Model(tree, sizeof(tree));
	Model* bushesModel = new Model(bushes, sizeof(bushes));
	Model* loginModel = new Model(login, sizeof(login));
	Model* plainModel = new Model(plain, sizeof(plain));
	Model* moonModel = new Model(moon, sizeof(moon), { 3, 3, 3 });
	Model* sunModel = new Model(sun, sizeof(sun), { 3, 3, 3 });
	Model* earthModel = new Model(earth, sizeof(earth), { 3, 3, 3 });
	Model* clock = new Model(clockModel, sizeof(clockModel), { 3, 3, 3 });

	Scene* scenesWithLogin[] = {
		new TriangleScene(triangleModel, basicShader),
		new ForestScene(treeModel, bushesModel, plainModel, clock, moonModel, treeShader, bushShader, groundShader, clockShader, basicShader),
		new SolarSystemScene(sunModel, earthModel, moonModel, basicShader),
		new ClockScene(clock, plainModel, clockShader, groundShader)
	};

	for (Scene* scene : scenesWithLogin)
	{
		TransformationComposite* loginTransformation = new TransformationComposite();
		loginTransformation->addTransformation(new Translation(glm::vec3(0.82f, -0.92f, -0.9f)));
		loginTransformation->addTransformation(new Scale(0.15f));
		scene->addObject(new DrawableObject(loginModel, normalShader, loginTransformation));
		scenes.push_back(scene);
	}

	scenes.push_back(new LoginScene(loginModel, normalShader));

	int width, height;
	glfwGetFramebufferSize(window, &width, &height);
	controller->resize(width, height);
	controller->setActiveScene(0);
}

void Application::run()
{
	double lastTime = glfwGetTime();

	while (!glfwWindowShouldClose(window))
	{
		double currentTime = glfwGetTime();
		float deltaTime = (float)(currentTime - lastTime);
		lastTime = currentTime;

		controller->update(deltaTime);

		Scene& scene = controller->getActiveScene();

		std::time_t now = std::time(nullptr);
		std::tm local;
		localtime_s(&local, &now);
		float secondsOfDay = (float)(local.tm_hour * 3600 + local.tm_min * 60 + local.tm_sec);

		glm::mat4 hourRotation = glm::rotate(glm::mat4(1.0f), secondsOfDay / 43200.0f * -glm::two_pi<float>(), glm::vec3(0.0f, 0.0f, 1.0f));
		glm::mat4 minuteRotation = glm::rotate(glm::mat4(1.0f), secondsOfDay / 3600.0f * -glm::two_pi<float>(), glm::vec3(0.0f, 0.0f, 1.0f));
		glm::mat4 secondRotation = glm::rotate(glm::mat4(1.0f), secondsOfDay / 60.0f * -glm::two_pi<float>(), glm::vec3(0.0f, 0.0f, 1.0f));

		clockShader->setShaderProgram();
		clockShader->setUniform("hourRotation", hourRotation);
		clockShader->setUniform("minuteRotation", minuteRotation);
		clockShader->setUniform("secondRotation", secondRotation);
		clockShader->resetShaderProgram();

		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

		scene.draw();

		glfwSwapBuffers(window);
		glfwPollEvents();
	}

	glfwDestroyWindow(window);
	glfwTerminate();
}
