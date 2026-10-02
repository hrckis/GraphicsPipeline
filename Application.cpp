#include "Application.h"

#include <stdio.h>
#include <stdlib.h>
#include <glm/trigonometric.hpp>

#include "Models/square.h"
#include "Models/sphere.h"
#include "Models/tree.h"
#include "Models/gift.h"
#include "Models/suzi_flat.h"
#include "Models/suzi_smooth.h"
#include "Models/bushes.h"
#include "Models/plain.h"

#include "Shader.h"
#include "DrawableObject.h"
#include "Models/login.h"
#include "Models/triangle.h"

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

		Transformation& t = scene->getObject(app->selectedObject)->getTransformation();

		const float step = 0.05f;
		float angle = glm::radians(10.0f);

		switch (key)
		{
			case GLFW_KEY_LEFT: 
				t.translate(glm::vec3(-step, 0.0f, 0.0f)); 
				break;

			case GLFW_KEY_RIGHT: 
				t.translate(glm::vec3(step, 0.0f, 0.0f));  
				break;

			case GLFW_KEY_UP: 
				t.translate(glm::vec3(0.0f, step, 0.0f));  
				break;

			case GLFW_KEY_DOWN: 
				t.translate(glm::vec3(0.0f, -step, 0.0f)); 
				break;

			case GLFW_KEY_KP_ADD: 
				t.scaleBy(1.1f); 
				break;

			case GLFW_KEY_KP_SUBTRACT: 
				t.scaleBy(0.9f); 
				break;

			case GLFW_KEY_X: 
				t.rotate(glm::vec3(angle, 0.0f, 0.0f)); 
				break;

			case GLFW_KEY_Y: 
				t.rotate(glm::vec3(0.0f, angle, 0.0f)); 
				break;

			case GLFW_KEY_Z: 
				t.rotate(glm::vec3(0.0f, 0.0f, angle)); 
				break;
		}
	}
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
	glfwSetWindowUserPointer(window, this);

	activeScene = 0;
	selectedObject = 0;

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
	Shader transformVertex(GL_VERTEX_SHADER, "Shaders/transform.vert");

	Shader basicFragment(GL_FRAGMENT_SHADER, "Shaders/basic.frag");
	Shader normalFragment(GL_FRAGMENT_SHADER, "Shaders/normal.frag");
	Shader redFragment(GL_FRAGMENT_SHADER, "Shaders/red.frag");
	Shader greenFragment(GL_FRAGMENT_SHADER, "Shaders/green.frag");
	Shader yellowFragment(GL_FRAGMENT_SHADER, "Shaders/yellow.frag");

	shaderPrograms.push_back(new ShaderProgram(transformVertex, basicFragment));
	shaderPrograms.push_back(new ShaderProgram(transformVertex, normalFragment));
	shaderPrograms.push_back(new ShaderProgram(transformVertex, redFragment));
	shaderPrograms.push_back(new ShaderProgram(transformVertex, greenFragment));
	shaderPrograms.push_back(new ShaderProgram(transformVertex, yellowFragment));
}

void Application::createModels()
{
	ShaderProgram* basic = shaderPrograms[0];
	ShaderProgram* normal = shaderPrograms[1];
	ShaderProgram* red = shaderPrograms[2];
	ShaderProgram* green = shaderPrograms[3];
	ShaderProgram* yellow = shaderPrograms[4];

	Model* triangleModel = new Model(triangle, sizeof(triangle));
	Model* squareModel = new Model(square, sizeof(square));
	Model* sphereModel = new Model(sphere, sizeof(sphere));
	Model* treeModel = new Model(tree, sizeof(tree));
	Model* giftModel = new Model(gift, sizeof(gift));
	Model* suziFlatModel = new Model(suziFlat, sizeof(suziFlat));
	Model* suziSmoothModel = new Model(suziSmooth, sizeof(suziSmooth));
	Model* bushesModel = new Model(bushes, sizeof(bushes));
	Model* plainModel = new Model(plain, sizeof(plain));
	Model* loginModel = new Model(login, sizeof(login));

	//Scene 1
	Scene* triangleScene = new Scene();
	triangleScene->addObject(new DrawableObject(triangleModel, basic, Transformation(glm::vec3(0.0f), 1.0f, glm::vec3(0.0f))));
	scenes.push_back(triangleScene);

	//Scene 2
	Scene* sphereScene = new Scene();
	sphereScene->addObject(new DrawableObject(sphereModel, normal, Transformation(glm::vec3(0.0f), 0.5f, glm::vec3(0.0f))));
	scenes.push_back(sphereScene);

	//Scene 3
	Scene* forestScene = new Scene();
	for (int i = 0; i < 6; i++)
	{
		float x = -0.75f + i * 0.3f;
		float y = -0.1f;
		float z = 0.0f; 

		Transformation treeTransformation(glm::vec3(x, y, z), 0.06f, glm::vec3(0.0f));
		forestScene->addObject(new DrawableObject(treeModel, green, treeTransformation));
	}

	for (int i = 0; i < 6; i++)
	{
		float x = -0.6f + i * 0.3f;
		float y = -0.5f;
		float z = -0.5f; 
		Transformation treeTransformation(glm::vec3(x, y, z), 0.06f, glm::vec3(0.0f));
		forestScene->addObject(new DrawableObject(treeModel, green, treeTransformation));
	}

	for (int i = 0; i < 12; i++)
	{
		float x = -0.9f + i * 0.165f;
		float y = -0.7f;
		float z = -0.7f;
		Transformation bushTransformation(glm::vec3(x, y, z), 0.5f, glm::vec3(0.0f));
		forestScene->addObject(new DrawableObject(bushesModel, green, bushTransformation));
	}
	forestScene->addObject(new DrawableObject(sphereModel, yellow, Transformation(glm::vec3(0.7f, 0.7f, 0.5f), 0.15f, glm::vec3(0.0f))));
	scenes.push_back(forestScene);

	//add login to all scenes
	for (Scene* scene : scenes)
		scene->addObject(new DrawableObject(loginModel, normal, Transformation(glm::vec3(0.82f, -0.92f, -0.9f), 0.15f, glm::vec3(0.0f))));

	//Scene 4
	Scene* loginScene = new Scene();
	loginScene->addObject(new DrawableObject(loginModel, normal, Transformation(glm::vec3(0.0f), 0.9f, glm::vec3(0.0f))));
	scenes.push_back(loginScene);
}

void Application::run()
{
	while (!glfwWindowShouldClose(window))
	{
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

		scenes[activeScene]->draw();

		glfwSwapBuffers(window);
		glfwPollEvents();
	}

	glfwDestroyWindow(window);
	glfwTerminate();
}