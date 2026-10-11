/**
* @file main.cpp
*
* @brief Main function of the application.
*
* @author Adam Hrcek
*
* @login HRC0018
*
* @year 2026
*/

#include "Application.h"

int main(void)
{
	Application* app = new Application();
	app->initialization();
	app->createShaders();
	app->createModels();
	app->run();
}