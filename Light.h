/**
 * @file Light.h
 * @author Adam Hrcek
 * @login HRC0018
 */

#pragma once
#include <glm/vec3.hpp>

#include "Observer/Subject.h"

class Light : public Subject<Light>
{
public:
	void setPosition(const glm::vec3& position);
	void setColor(const glm::vec3& color);
	void setAttenuation(float constant, float linear, float quadratic);

	glm::vec3 getPosition() const;
	glm::vec3 getColor() const;
	glm::vec3 getAttenuation() const;

private:
	glm::vec3 position = glm::vec3(0.0f);
	glm::vec3 color = glm::vec3(1.0f);
	glm::vec3 attenuation = glm::vec3(1.0f, 0.09f, 0.032f);
};
