#include "Application.h"

#include <stdio.h>
#include <stdlib.h>

#include "Models/square.h"
#include "Models/sphere.h"
#include "Models/tree.h"
#include "Models/gift.h"
#include "Models/suzi_flat.h"
#include "Models/suzi_smooth.h"
#include "Models/bushes.h"
#include "Models/plain.h"

void Application::error_callback(int error, const char* description)
{
	fputs(description, stderr);
}

void Application::key_callback(GLFWwindow* window, int key, int scancode, int action, int mods)
{
	if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS)
		glfwSetWindowShouldClose(window, GL_TRUE);
}

void Application::initialization()
{
	glfwSetErrorCallback(error_callback);
	
	//Initialize GLFW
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

	//Initialize GLAD and load OpenGL function pointers
	if (!gladLoadGL((GLADloadfunc)glfwGetProcAddress))
	{
		printf("GLAD initialization failed\n");
		exit(EXIT_FAILURE);
	}

	//Get version info
	printf("OpenGL Version: %s\n", glGetString(GL_VERSION));
	printf("Vendor %s\n", glGetString(GL_VENDOR));
	printf("Renderer %s\n", glGetString(GL_RENDERER));
	printf("GLSL %s\n", glGetString(GL_SHADING_LANGUAGE_VERSION));
	int major, minor, revision;
	glfwGetVersion(&major, &minor, &revision);
	printf("Using GLFW %i.%i.%i\n", major, minor, revision);

	//Do depth comparisons and update the depth buffer.
	glEnable(GL_DEPTH_TEST);
}

void Application::createShaders()
{
	shaderPrograms.push_back(new ShaderProgram("Shaders/square.vert", "Shaders/basic.frag"));
	shaderPrograms.push_back(new ShaderProgram("Shaders/sphere.vert", "Shaders/normal.frag"));
	shaderPrograms.push_back(new ShaderProgram("Shaders/tree.vert", "Shaders/red.frag"));
	shaderPrograms.push_back(new ShaderProgram("Shaders/gift.vert", "Shaders/normal.frag"));
	shaderPrograms.push_back(new ShaderProgram("Shaders/suzi_flat.vert", "Shaders/basic.frag"));
	shaderPrograms.push_back(new ShaderProgram("Shaders/suzi_smooth.vert", "Shaders/normal.frag"));
	shaderPrograms.push_back(new ShaderProgram("Shaders/bushes.vert", "Shaders/green.frag"));
	shaderPrograms.push_back(new ShaderProgram("Shaders/plain.vert", "Shaders/basic.frag"));
}

void Application::createModels()
{
	models.push_back(new Model(square, sizeof(square)));
	models.push_back(new Model(sphere, sizeof(sphere)));
	models.push_back(new Model(tree, sizeof(tree)));
	models.push_back(new Model(gift, sizeof(gift)));
	models.push_back(new Model(suziFlat, sizeof(suziFlat)));
	models.push_back(new Model(suziSmooth, sizeof(suziSmooth)));
	models.push_back(new Model(bushes, sizeof(bushes)));
	models.push_back(new Model(plain, sizeof(plain)));
}

void Application::run()
{
	while (!glfwWindowShouldClose(window))
	{
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

		for (size_t i = 0; i < models.size(); i++)
		{
			shaderPrograms[i]->use();
			models[i]->draw();
		}

		glfwSwapBuffers(window);
		glfwPollEvents();
	}

	glfwDestroyWindow(window);
	glfwTerminate();
}