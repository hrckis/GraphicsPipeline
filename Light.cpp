/**
 * @file Light.cpp
 * @author Adam Hrcek
 * @login HRC0018
 */

#include "Light.h"

void Light::setPosition(const glm::vec3& position)
{
	this->position = position;
	notifyObservers();
}

void Light::setColor(const glm::vec3& color)
{
	this->color = color;
	notifyObservers();
}

void Light::setAttenuation(float constant, float linear, float quadratic)
{
	attenuation = glm::vec3(constant, linear, quadratic);
	notifyObservers();
}

glm::vec3 Light::getPosition() const
{
	return position;
}

glm::vec3 Light::getColor() const
{
	return color;
}

glm::vec3 Light::getAttenuation() const
{
	return attenuation;
}
