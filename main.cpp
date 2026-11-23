/**
 * @file main.cpp
 * @author Adam Hrcek
 * @login HRC0018
 */

#include "Application.h"

int main(void)
{
	Application* app = new Application();
	app->initialization();
	app->createScenes();
	app->run();
}