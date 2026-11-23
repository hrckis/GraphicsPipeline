/**
 * @file Light.cpp
 * @author Adam Hrcek
 * @login HRC0018
 */

#include "Lights/Light.h"
#include "Transformations/Transformation.h"
#include <glm/vec4.hpp>
#include <glm/trigonometric.hpp>

Light::Light(LightType type)
	: type(type)
{
}

void Light::notifyObservers() const
{
	for (Observer* observer : observers)
		observer->update(*this);
}

void Light::setPosition(const glm::vec3& position)
{
	this->position = position;
}

void Light::setDirection(const glm::vec3& direction)
{
	this->direction = direction;
}

void Light::setColor(const glm::vec3& color)
{
	this->color = color;
}

void Light::setAttenuation(float constant, float linear, float quadratic)
{
	attenuation = glm::vec3(constant, linear, quadratic);
}

void Light::setCone(float outerAngle, float innerAngle)
{
	alpha = glm::cos(glm::radians(outerAngle));
	beta = glm::cos(glm::radians(innerAngle));
}

void Light::setMovement(const Transformation* movement)
{
	this->movement = movement;
}

void Light::setIndex(int index)
{
	this->index = index;
}

LightType Light::getType() const
{
	return type;
}

glm::vec3 Light::getPosition() const
{
	if (movement)
		return glm::vec3(movement->getMatrix() * glm::vec4(0.0f, 0.0f, 0.0f, 1.0f));

	return position;
}

glm::vec3 Light::getDirection() const
{
	return direction;
}

glm::vec3 Light::getColor() const
{
	return color;
}

glm::vec3 Light::getAttenuation() const
{
	return attenuation;
}

float Light::getAlpha() const
{
	return alpha;
}

float Light::getBeta() const
{
	return beta;
}

int Light::getIndex() const
{
	return index;
}
