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
#include <stb_image.h>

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
#include "Models/sphere.h"
#include "Models/spaceStation.h"
#include "Models/spaceProbe.h"
#include "Models/spaceAstronaut.h"
#include "Scenes/TriangleScene.h"
#include "Scenes/ForestScene.h"
#include "Scenes/LoginScene.h"
#include "Scenes/SolarSystemScene.h"
#include "Scenes/BallsScene.h"
#include "Scenes/NormalsScene.h"
#include "Scenes/BacklightScene.h"
#include "Scenes/TextureScene.h"
#include "Shader.h"
#include "ShaderProgram.h"
#include "Model.h"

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
	Shader treeVertex(GL_VERTEX_SHADER, "Shaders/tree.vert");
	Shader bushVertex(GL_VERTEX_SHADER, "Shaders/bush.vert");
	Shader groundVertex(GL_VERTEX_SHADER, "Shaders/ground.vert");
	Shader clockVertex(GL_VERTEX_SHADER, "Shaders/clock.vert");
	Shader lightVertex(GL_VERTEX_SHADER, "Shaders/light.vert");
	Shader lightColorVertex(GL_VERTEX_SHADER, "Shaders/lightColor.vert");
	Shader normalModelVertex(GL_VERTEX_SHADER, "Shaders/normalModel.vert");
	Shader normalNoneVertex(GL_VERTEX_SHADER, "Shaders/normalNone.vert");
	Shader basicFragment(GL_FRAGMENT_SHADER, "Shaders/basic.frag");
	Shader normalFragment(GL_FRAGMENT_SHADER, "Shaders/normal.frag");
	Shader constantFragment(GL_FRAGMENT_SHADER, "Shaders/constant.frag");
	Shader lambertFragment(GL_FRAGMENT_SHADER, "Shaders/lambert.frag");
	Shader phongFragment(GL_FRAGMENT_SHADER, "Shaders/phong.frag");
	Shader blinnFragment(GL_FRAGMENT_SHADER, "Shaders/blinn.frag");
	Shader lightSourceFragment(GL_FRAGMENT_SHADER, "Shaders/lightSource.frag");
	Shader phongNoCheckFragment(GL_FRAGMENT_SHADER, "Shaders/phongNoCheck.frag");
	Shader textureVertex(GL_VERTEX_SHADER, "Shaders/texture.vert");
	Shader textureFragment(GL_FRAGMENT_SHADER, "Shaders/texture.frag");

	shaders.basic = new ShaderProgram(transformVertex, basicFragment);
	shaders.login = new ShaderProgram(transformVertex, normalFragment);
	shaders.lightSource = new ShaderProgram(transformVertex, lightSourceFragment);
	shaders.ground = new ShaderProgram(groundVertex, phongFragment);
	shaders.tree = new ShaderProgram(treeVertex, phongFragment);
	shaders.bush = new ShaderProgram(bushVertex, phongFragment);
	shaders.clock = new ShaderProgram(clockVertex, phongFragment);

	shaders.constant = new ShaderProgram(lightVertex, constantFragment);
	shaders.lambert = new ShaderProgram(lightVertex, lambertFragment);
	shaders.phong = new ShaderProgram(lightVertex, phongFragment);
	shaders.blinn = new ShaderProgram(lightVertex, blinnFragment);

	shaders.sun = new ShaderProgram(lightColorVertex, constantFragment);
	shaders.planetPhong = new ShaderProgram(lightColorVertex, phongFragment);
	shaders.planetBlinn = new ShaderProgram(lightColorVertex, blinnFragment);

	shaders.normalModel = new ShaderProgram(normalModelVertex, phongFragment);
	shaders.normalNone = new ShaderProgram(normalNoneVertex, phongFragment);

	shaders.phongNoCheck = new ShaderProgram(lightVertex, phongNoCheckFragment);

	shaders.texture = new ShaderProgram(textureVertex, textureFragment);
}

void Application::createModels()
{
	int texWidth, texHeight, channels;
	GLuint tex;
	stbi_set_flip_vertically_on_load(true);
	unsigned char* data = stbi_load("Textures/wood.jpg", &texWidth, &texHeight, &channels, 4);

	glActiveTexture(GL_TEXTURE0);
	glGenTextures(1, &tex);
	glBindTexture(GL_TEXTURE_2D, tex);
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, texWidth, texHeight, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);
	glGenerateMipmap(GL_TEXTURE_2D);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);

	stbi_image_free(data);

	Models models;
	models.triangle = new Model(triangle, sizeof(triangle));
	models.tree = new Model(tree, sizeof(tree));
	models.bushes = new Model(bushes, sizeof(bushes));
	models.login = new Model(login, sizeof(login));
	models.plain = new Model(plain, sizeof(plain), { 3, 3, 2 });
	models.moon = new Model(moon, sizeof(moon), { 3, 3, 3 });
	models.sun = new Model(sun, sizeof(sun), { 3, 3, 3 });
	models.earth = new Model(earth, sizeof(earth), { 3, 3, 3 });
	models.clock = new Model(clockModel, sizeof(clockModel), { 3, 3, 3 });
	models.sphere = new Model(sphere, sizeof(sphere));
	models.spaceStation = new Model(spaceStation, sizeof(spaceStation), { 3, 3, 3 });
	models.spaceProbe = new Model(spaceProbe, sizeof(spaceProbe), { 3, 3, 3 });
	models.astronaut = new Model(astronaut, sizeof(astronaut), { 3, 3, 3 });
	models.plainTexture = new Model(plain, sizeof(plain), { 3, 3, 2 });

	scenes.push_back(new TriangleScene(models.triangle, models.login, shaders.basic, shaders.login));
	scenes.push_back(new ForestScene(models.tree, models.bushes, models.plain, models.clock, models.moon, models.login, models.sphere,
		shaders.tree, shaders.bush, shaders.ground, shaders.clock, shaders.basic, shaders.login, shaders.lightSource));
	scenes.push_back(new SolarSystemScene(models.sun, models.earth, models.moon, models.spaceStation, models.spaceProbe, models.astronaut, models.login,
		shaders.sun, shaders.planetPhong, shaders.planetBlinn, shaders.login));
	scenes.push_back(new BallsScene(models.sphere, models.login, shaders.constant, shaders.lambert, shaders.phong, shaders.blinn, shaders.login));
	scenes.push_back(new LoginScene(models.login, shaders.login));
	scenes.push_back(new NormalsScene(models.sphere, models.login, shaders.normalNone, shaders.normalModel, shaders.phong, shaders.login));
	scenes.push_back(new BacklightScene(models.sphere, models.login, shaders.phongNoCheck, shaders.login));
	scenes.push_back(new TextureScene(models.plainTexture, shaders.texture));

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

		shaders.clock->setShaderProgram();
		shaders.clock->setUniform("hourRotation", hourRotation);
		shaders.clock->setUniform("minuteRotation", minuteRotation);
		shaders.clock->setUniform("secondRotation", secondRotation);
		shaders.clock->resetShaderProgram();

		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

		scene.draw();

		glfwSwapBuffers(window);
		glfwPollEvents();
	}

	glfwDestroyWindow(window);
	glfwTerminate();
}
