/**
* @file Application.cpp
*
* @brief Definition of the Application class.
*
* @author Adam Hrcek
*
* @login HRC0018
*
* @year 2026
*/

#include <stdio.h>
#include <stdlib.h>
#include <glm/trigonometric.hpp>

#include "Application.h"
#include "Models/tree.h"
#include "Models/clock.h"
#include "Models/bushes.h"
#include "Models/login.h"
#include "Models/triangle.h"
#include "Models/moon.h"
#include "Models/sun.h"
#include "Models/earth.h"
#include "Transformations/Translation.h"
#include "Transformations/Rotation.h"
#include "Transformations/Scale.h"
#include "Transformations/TransformationComposite.h"
#include "Transformations/TransformationFactory.h"
#include "Scenes/TriangleScene.h"
#include "Scenes/ForestScene.h"
#include "Scenes/LoginScene.h"
#include "Scenes/SolarSystemScene.h"
#include "Scenes/ClockScene.h"
#include "Rendering/Shader.h"
#include "Rendering/DrawableObject.h"

void Application::error_callback(int error, const char* description)
{
	fputs(description, stderr);
}

void Application::key_callback(GLFWwindow* window, int key, int scancode, int action, int mods)
{
	Application* app = (Application*)glfwGetWindowUserPointer(window);

	int index = -1;

	if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS) 
		glfwSetWindowShouldClose(window, GL_TRUE);

	if (key >= GLFW_KEY_1 && key <= GLFW_KEY_9)
		index = key - GLFW_KEY_1;
	else if (key >= GLFW_KEY_KP_1 && key <= GLFW_KEY_KP_9)
		index = key - GLFW_KEY_KP_1;

	if (action == GLFW_PRESS && index >= 0 && index < (int)app->scenes.size())
	{
		app->activeScene = index;
		app->selectedObject = 0;
		printf("Active scene: %d\n", index + 1);
	}

	if (action == GLFW_PRESS || action == GLFW_REPEAT)
	{
		Scene* scene = app->scenes[app->activeScene];

		if (key == GLFW_KEY_TAB && action == GLFW_PRESS)
		{
			app->selectedObject = (app->selectedObject + 1) % scene->getObjectCount();
			printf("Selected object: %d\n", app->selectedObject);
		}

		DrawableObject* object = scene->getObject(app->selectedObject);
		TransformationComposite& world = object->getWorldTransformation();
		TransformationComposite& local = object->getLocalTransformation();

		const float step = 0.05f;
		float angle = glm::radians(10.0f);

		switch (key)
		{
			case GLFW_KEY_LEFT:        
				world.addTransformation(new Translation(glm::vec3(-step, 0.0f, 0.0f))); 
				break;
			case GLFW_KEY_RIGHT:       
				world.addTransformation(new Translation(glm::vec3(step, 0.0f, 0.0f)));  
				break;
			case GLFW_KEY_UP:          
				world.addTransformation(new Translation(glm::vec3(0.0f, step, 0.0f)));  
				break;
			case GLFW_KEY_DOWN:        
				world.addTransformation(new Translation(glm::vec3(0.0f, -step, 0.0f))); 
				break;
			case GLFW_KEY_KP_ADD:      
				local.addTransformation(new Scale(1.1f)); 
				break;
			case GLFW_KEY_KP_SUBTRACT: 
				local.addTransformation(new Scale(0.9f)); 
				break;
			case GLFW_KEY_X:           
				local.addTransformation(new Rotation(angle, glm::vec3(1.0f, 0.0f, 0.0f))); 
				break;
			case GLFW_KEY_Y:           
				local.addTransformation(new Rotation(angle, glm::vec3(0.0f, 1.0f, 0.0f))); 
				break;
			case GLFW_KEY_Z:           
				local.addTransformation(new Rotation(angle, glm::vec3(0.0f, 0.0f, 1.0f))); 
				break;
		}
	}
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
	glfwSetKeyCallback(window, key_callback);
	glfwSetWindowUserPointer(window, this);

	activeScene = 0;
	selectedObject = 0;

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

	glEnable(GL_DEPTH_TEST);
}

void Application::createShaders()
{
	Shader transformVertex(GL_VERTEX_SHADER, "Shaders/transform.vert");
	Shader basicFragment(GL_FRAGMENT_SHADER, "Shaders/basic.frag");
	Shader normalFragment(GL_FRAGMENT_SHADER, "Shaders/normal.frag");
	Shader redFragment(GL_FRAGMENT_SHADER, "Shaders/red.frag");
	Shader greenFragment(GL_FRAGMENT_SHADER, "Shaders/green.frag");
	Shader yellowFragment(GL_FRAGMENT_SHADER, "Shaders/yellow.frag");

	resources.addShaderProgram("basic", new ShaderProgram(transformVertex, basicFragment));
	resources.addShaderProgram("normal", new ShaderProgram(transformVertex, normalFragment));
	resources.addShaderProgram("red", new ShaderProgram(transformVertex, redFragment));
	resources.addShaderProgram("green", new ShaderProgram(transformVertex, greenFragment));
	resources.addShaderProgram("yellow", new ShaderProgram(transformVertex, yellowFragment));
}

void Application::createModels()
{
	resources.addModel("triangle", new Model(triangle, sizeof(triangle)));
	resources.addModel("tree", new Model(tree, sizeof(tree)));
	resources.addModel("bushes", new Model(bushes, sizeof(bushes)));
	resources.addModel("login", new Model(login, sizeof(login)));
	resources.addModel("moon", new Model(moon, sizeof(moon), 9));
	resources.addModel("sun", new Model(sun, sizeof(sun), 9));
	resources.addModel("earth", new Model(earth, sizeof(earth), 9));
	resources.addModel("clock", new Model(clockModel, sizeof(clockModel), 9));

	scenes.push_back(new TriangleScene(resources));
	scenes.push_back(new ForestScene(resources));
	scenes.push_back(new SolarSystemScene(resources));
	scenes.push_back(new ClockScene(resources));

	for (Scene* scene : scenes)
		scene->addObject(new DrawableObject(resources.getModel("login"), resources.getShaderProgram("normal"),
			createTransformation(glm::vec3(0.82f, -0.92f, -0.9f), 0.15f, glm::vec3(0.0f))));

	scenes.push_back(new LoginScene(resources));
}

void Application::run()
{
	double lastTime = glfwGetTime();

	while (!glfwWindowShouldClose(window))
	{
		double currentTime = glfwGetTime();
		float deltaTime = (float)(currentTime - lastTime);
		lastTime = currentTime;

		scenes[activeScene]->update(deltaTime);

		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

		scenes[activeScene]->draw();

		glfwSwapBuffers(window);
		glfwPollEvents();
	}

	glfwDestroyWindow(window);
	glfwTerminate();
}