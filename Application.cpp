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
#include <glm/ext/matrix_projection.hpp>

#include "Application.h"
#include "Models/tree.h"
#include "Models/bushes.h"
#include "Models/login.h"
#include "Models/moon.h"
#include "Models/sun.h"
#include "Models/earth.h"
#include "Models/plain.h"
#include "Models/clock.h"
#include "Models/sphere.h"
#include "Models/spaceStation.h"
#include "Models/spaceProbe.h"
#include "Models/spaceAstronaut.h"
#include "Models/shrek.h"
#include "Models/car.h"
#include "Models/wall.h"
#include "Models/door.h"
#include "Models/whiteboard.h"
#include "Models/skybox.h"
#include "Models/eb408.h"
#include "Models/terrain.h"
#include "Models/triangle.h"
#include "Scenes/ForestScene.h"
#include "Scenes/TriangleScene.h"
#include "Scenes/SolarSystemScene.h"
#include "Scenes/BallsScene.h"
#include "Scenes/NormalsScene.h"
#include "Scenes/BacklightScene.h"
#include "Scenes/TerrainScene.h"
#include "Scenes/BezierScene.h"
#include "Scenes/ClassScene.h"
#include "Shader.h"
#include "ShaderProgram.h"
#include "Model.h"
#include "Texture.h"
#include "CubeMap.h"

void Application::error_callback(int error, const char* description)
{
	fputs(description, stderr);
}

void Application::key_callback(GLFWwindow* window, int key, int scancode, int action, int mods)
{
	Application* app = (Application*)glfwGetWindowUserPointer(window);
	app->onKey(key, action);
}

void Application::cursor_position_callback(GLFWwindow* window, double x, double y)
{
	Application* app = (Application*)glfwGetWindowUserPointer(window);
	app->onCursorMove(x, y);
}

void Application::framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
	Application* app = (Application*)glfwGetWindowUserPointer(window);
	app->resize(width, height);
}

void Application::mouse_button_callback(GLFWwindow* window, int button, int action, int mods)
{
	Application* app = (Application*)glfwGetWindowUserPointer(window);
	app->onMouseButton(button, action);
}

void Application::onMouseButton(int button, int action)
{
	if (button != GLFW_MOUSE_BUTTON_LEFT || action != GLFW_PRESS)
		return;

	int width, height;
	glfwGetFramebufferSize(window, &width, &height);

	GLbyte color[4];
	GLfloat depth;
	GLuint index;

	GLint x = (GLint)lastX;
	GLint y = (GLint)lastY;
	int newy = height - y;

	glReadPixels(x, newy, 1, 1, GL_RGBA, GL_UNSIGNED_BYTE, color);
	glReadPixels(x, newy, 1, 1, GL_DEPTH_COMPONENT, GL_FLOAT, &depth);
	glReadPixels(x, newy, 1, 1, GL_STENCIL_INDEX, GL_UNSIGNED_INT, &index);

	printf("Clicked on pixel %d, %d, color %02hhx%02hhx%02hhx%02hhx, depth %f, stencil index %u\n",
		x, y, color[0], color[1], color[2], color[3], depth, index);

	Camera& camera = getActiveScene().getCamera();
	glm::vec3 screenX = glm::vec3(x, newy, depth);
	glm::vec4 viewPort = glm::vec4(0, 0, width, height);
	glm::vec3 pos = glm::unProject(screenX, camera.getViewMatrix(), camera.getProjectionMatrix(), viewPort);

	printf("unProject [%f,%f,%f]\n", pos.x, pos.y, pos.z);

	Scene& scene = getActiveScene();

	if (mode == Mode::Select)
		scene.select((int)index);
	else if (depth < 1.0f && mode == Mode::Insert)
		scene.placeModel(pos, (int)index);
	else if (depth < 1.0f && mode == Mode::Path)
	{
		if (!hasPathStart)
		{
			pathStart = pos;
			hasPathStart = true;
			printf("Point A set\n");
		}
		else
		{
			scene.addMovingModel(pathStart, pos);
			hasPathStart = false;
			printf("Point B set\n");
		}
	}
}

void Application::update(float deltaTime)
{
	const float speed = 5.0f;
	Camera& camera = getActiveScene().getCamera();
	float distance = speed * deltaTime;

	if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) camera.moveForward(distance);
	if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) camera.moveForward(-distance);
	if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) camera.moveRight(distance);
	if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) camera.moveRight(-distance);
}

void Application::onKey(int key, int action)
{
	if (action != GLFW_PRESS) return;

	if (key == GLFW_KEY_ESCAPE) 
	{
		glfwSetWindowShouldClose(window, GL_TRUE);
	}

	if (key == GLFW_KEY_V) {
		mode = Mode::Select;
		printf("select\n");
	}
	if (key == GLFW_KEY_I) {
		mode = Mode::Insert;
		printf("insert\n");
	}
	if (key == GLFW_KEY_P) {
		mode = Mode::Path;
		hasPathStart = false;
		printf("path\n");
	}
	if (key == GLFW_KEY_F) {
		getActiveScene().toggleFlashlight();
		printf("flashlight\n");
	}

	int index;
	if (key >= GLFW_KEY_KP_1 && key <= GLFW_KEY_KP_9)
	{
		index = key - GLFW_KEY_KP_1;
	}
	else
	{
		return;
	}

	if (setActiveScene(index))
	{
		printf("Active scene: %d\n", index + 1);
	}
}

void Application::onCursorMove(double x, double y)
{
	if (glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_RIGHT) == GLFW_PRESS)
	{
		const float sensitivity = 0.005f;
		float deltaAlpha = (float)(y - lastY) * sensitivity;
		float deltaFi = (float)(x - lastX) * sensitivity;
		getActiveScene().getCamera().rotate(deltaAlpha, deltaFi);
	}

	lastX = x;
	lastY = y;
}

void Application::resize(int width, int height)
{
	glViewport(0, 0, width, height);

	if (width == 0 || height == 0)
		return;

	for (Scene* scene : scenes) {
		scene->getCamera().setAspectRatio((float)width / (float)height);
	}
}

bool Application::setActiveScene(int index)
{
	if (index < 0 || index >= (int)scenes.size()) return false;

	getActiveScene().deactivate();
	activeScene = index;
	getActiveScene().activate();
	hasPathStart = false;
	return true;
}

Scene& Application::getActiveScene() const
{
	return *scenes[activeScene];
}

void Application::initialization()
{
	glfwSetErrorCallback(error_callback);

	if (!glfwInit())
	{ 
		exit(EXIT_FAILURE);
	}

	glfwWindowHint(GLFW_SAMPLES, 4);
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
	int a;
	glGetIntegerv(GL_MAX_TEXTURE_IMAGE_UNITS, &a);
	printf("Texture units: %d\n", a);

	glfwSetWindowUserPointer(window, this);
	glfwSetKeyCallback(window, key_callback);
	glfwSetCursorPosCallback(window, cursor_position_callback);
	glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
	glfwSetMouseButtonCallback(window, mouse_button_callback);

	glEnable(GL_STENCIL_TEST);
	glStencilOp(GL_KEEP, GL_KEEP, GL_REPLACE);
	glEnable(GL_DEPTH_TEST);
	glEnable(GL_MULTISAMPLE);
	glEnable(GL_TEXTURE_CUBE_MAP_SEAMLESS);
}

void Application::createScenes()
{
	Shader vertexColorVertex(GL_VERTEX_SHADER, "Shaders/vertexColor.vert");
	Shader litTreeVertex(GL_VERTEX_SHADER, "Shaders/litTree.vert");
	Shader litGrassInstancedVertex(GL_VERTEX_SHADER, "Shaders/litGrassInstanced.vert");
	Shader litTextureTiledVertex(GL_VERTEX_SHADER, "Shaders/litTextureTiled.vert");
	Shader clockVertex(GL_VERTEX_SHADER, "Shaders/clock.vert");
	Shader litVertex(GL_VERTEX_SHADER, "Shaders/lit.vert");
	Shader litVertexColorVertex(GL_VERTEX_SHADER, "Shaders/litVertexColor.vert");
	Shader normalMat3Vertex(GL_VERTEX_SHADER, "Shaders/normalMat3.vert");
	Shader normalNoTransformVertex(GL_VERTEX_SHADER, "Shaders/normalNoTransform.vert");
	Shader vertexColorFragment(GL_FRAGMENT_SHADER, "Shaders/vertexColor.frag");
	Shader vertexColorAbsFragment(GL_FRAGMENT_SHADER, "Shaders/vertexColorAbs.frag");
	Shader objectColorFragment(GL_FRAGMENT_SHADER, "Shaders/objectColor.frag");
	Shader lambertFragment(GL_FRAGMENT_SHADER, "Shaders/lambert.frag");
	Shader phongFragment(GL_FRAGMENT_SHADER, "Shaders/phong.frag");
	Shader blinnFragment(GL_FRAGMENT_SHADER, "Shaders/blinn.frag");
	Shader uniformColorFragment(GL_FRAGMENT_SHADER, "Shaders/uniformColor.frag");
	Shader phongNoCheckFragment(GL_FRAGMENT_SHADER, "Shaders/phongNoCheck.frag");
	Shader litTextureVertex(GL_VERTEX_SHADER, "Shaders/litTexture.vert");
	Shader phongTextureFragment(GL_FRAGMENT_SHADER, "Shaders/phongTexture.frag");
	Shader skyboxVertex(GL_VERTEX_SHADER, "Shaders/skybox.vert");
	Shader skyboxFragment(GL_FRAGMENT_SHADER, "Shaders/skybox.frag");

	ShaderProgram* moonShader = new ShaderProgram(vertexColorVertex, vertexColorFragment);
	ShaderProgram* loginShader = new ShaderProgram(vertexColorVertex, vertexColorAbsFragment);
	ShaderProgram* triangleShader = new ShaderProgram(vertexColorVertex, vertexColorFragment);
	ShaderProgram* fireflyShader = new ShaderProgram(vertexColorVertex, uniformColorFragment);
	ShaderProgram* orangeBallShader = new ShaderProgram(vertexColorVertex, uniformColorFragment);
	orangeBallShader->setShaderProgram();
	orangeBallShader->setUniform("color", glm::vec3(1.0f, 0.5f, 0.1f));
	orangeBallShader->resetShaderProgram();
	ShaderProgram* groundShader = new ShaderProgram(litTextureTiledVertex, phongTextureFragment);
	groundShader->setShaderProgram();
	groundShader->setUniform("specularStrength", 0.1f);
	groundShader->resetShaderProgram();
	ShaderProgram* treeShader = new ShaderProgram(litTreeVertex, phongFragment);
	ShaderProgram* grassShader = new ShaderProgram(litGrassInstancedVertex, phongFragment);
	clockShader = new ShaderProgram(clockVertex, phongFragment);

	ShaderProgram* constantShader = new ShaderProgram(litVertex, objectColorFragment);
	ShaderProgram* lambertShader = new ShaderProgram(litVertex, lambertFragment);
	ShaderProgram* phongShader = new ShaderProgram(litVertex, phongFragment);
	ShaderProgram* blinnShader = new ShaderProgram(litVertex, blinnFragment);

	ShaderProgram* sunShader = new ShaderProgram(litVertexColorVertex, objectColorFragment);
	ShaderProgram* planetPhongShader = new ShaderProgram(litVertexColorVertex, phongFragment);
	ShaderProgram* planetBlinnShader = new ShaderProgram(litVertexColorVertex, blinnFragment);

	ShaderProgram* normalModelShader = new ShaderProgram(normalMat3Vertex, phongFragment);
	ShaderProgram* normalNoneShader = new ShaderProgram(normalNoTransformVertex, phongFragment);

	ShaderProgram* phongNoCheckShader = new ShaderProgram(litVertex, phongNoCheckFragment);

	ShaderProgram* textureLitShader = new ShaderProgram(litTextureVertex, phongTextureFragment);
	ShaderProgram* skyboxShader = new ShaderProgram(skyboxVertex, skyboxFragment);

	Texture* grassTexture = new Texture("Textures/grass.png", 0);
	Texture* shrekTexture = new Texture("Textures/shrek.png", 1);
	Texture* carTexture = new Texture("Textures/car.png", 2);
	Texture* wallTexture = new Texture("Textures/wall.png", 3);
	Texture* doorTexture = new Texture("Textures/T_door_basecolor.png", 4);
	Texture* whiteboardTexture = new Texture("Textures/T_Whiteboard_BaseColor.png", 5);
	CubeMap* skyboxCubeMap = new CubeMap({ "Textures/posx.jpg", "Textures/negx.jpg", "Textures/posy.jpg",
		"Textures/negy.jpg", "Textures/posz.jpg", "Textures/negz.jpg" }, 6);
	Texture* eb408Texture = new Texture("Textures/T_EB408.png", 7);

	Model* treeModel = new Model(tree, sizeof(tree));
	Model* forestBushesModel = new Model(bushes, sizeof(bushes));
	Model* loginModel = new Model(login, sizeof(login));
	Model* triangleModel = new Model(triangle, sizeof(triangle));
	Model* plainModel = new Model(plain, sizeof(plain), { 3, 3, 2 });
	Model* moonModel = new Model(moon, sizeof(moon), { 3, 3, 3 });
	Model* sunModel = new Model(sun, sizeof(sun), { 3, 3, 3 });
	Model* earthModel = new Model(earth, sizeof(earth), { 3, 3, 3 });
	Model* clockModel = new Model(clockVertices, sizeof(clockVertices), { 3, 3, 3 });
	Model* sphereModel = new Model(sphere, sizeof(sphere));
	Model* spaceStationModel = new Model(spaceStation, sizeof(spaceStation), { 3, 3, 3 });
	Model* spaceProbeModel = new Model(spaceProbe, sizeof(spaceProbe), { 3, 3, 3 });
	Model* astronautModel = new Model(astronaut, sizeof(astronaut), { 3, 3, 3 });
	Model* shrekModel = new Model(shrek, sizeof(shrek), { 3, 3, 2 });
	Model* carModel = new Model(car, sizeof(car), { 3, 3, 2 });
	Model* wallModel = new Model(wall, sizeof(wall), { 3, 3, 2 });
	Model* doorModel = new Model(door, sizeof(door), { 3, 3, 2 });
	Model* whiteboardModel = new Model(whiteboard, sizeof(whiteboard), { 3, 3, 2 });
	Model* skyboxModel = new Model(skybox, sizeof(skybox), { 3, 3, 2 });
	Model* eb408Model = new Model(eb408, sizeof(eb408), { 3, 3, 2 });
	Model* terrainModel = new Model(terrain, sizeof(terrain), { 3, 3, 2 });

	scenes.push_back(new ForestScene(treeModel, forestBushesModel, plainModel, moonModel, loginModel, sphereModel,
		treeShader, grassShader, groundShader, moonShader, orangeBallShader, loginShader, fireflyShader, grassTexture));
	scenes.push_back(new SolarSystemScene(sunModel, earthModel, moonModel, spaceStationModel, spaceProbeModel, astronautModel, loginModel,
		sunShader, planetPhongShader, planetBlinnShader, loginShader));
	scenes.push_back(new BallsScene(sphereModel, loginModel, constantShader, lambertShader, phongShader, blinnShader, loginShader));
	scenes.push_back(new TriangleScene(triangleModel, loginModel, triangleShader, loginShader));
	scenes.push_back(new NormalsScene(sphereModel, loginModel, normalNoneShader, normalModelShader, phongShader, loginShader));
	scenes.push_back(new BacklightScene(sphereModel, loginModel, phongNoCheckShader, loginShader));
	scenes.push_back(new TerrainScene(terrainModel, treeModel, skyboxModel, loginModel, clockModel, sphereModel,
		textureLitShader, treeShader, skyboxShader, loginShader, clockShader, phongShader, orangeBallShader, grassTexture, skyboxCubeMap));
	scenes.push_back(new BezierScene(carModel, wallModel, plainModel, skyboxModel, loginModel,
		textureLitShader, groundShader, skyboxShader, loginShader,
		carTexture, wallTexture, grassTexture, skyboxCubeMap));
	scenes.push_back(new ClassScene(eb408Model, doorModel, whiteboardModel, shrekModel, skyboxModel, loginModel,
		textureLitShader, skyboxShader, loginShader,
		eb408Texture, doorTexture, whiteboardTexture, shrekTexture, skyboxCubeMap));

	int width, height;
	glfwGetFramebufferSize(window, &width, &height);
	resize(width, height);
	setActiveScene(0);
}

void Application::run()
{
	double lastTime = glfwGetTime();

	while (!glfwWindowShouldClose(window))
	{
		double currentTime = glfwGetTime();
		float deltaTime = (float)(currentTime - lastTime);
		lastTime = currentTime;

		update(deltaTime);

		Scene& scene = getActiveScene();
		scene.update();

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

		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);

		scene.draw();

		glfwSwapBuffers(window);
		glfwPollEvents();
	}

	glfwDestroyWindow(window);
	glfwTerminate();
}
