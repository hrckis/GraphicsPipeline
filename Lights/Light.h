/**
 * @file Light.h
 * @author Adam Hrcek
 * @login HRC0018
 */

#pragma once
#include <glm/vec3.hpp>

#include "Observer/Subject.h"

class Transformation;

enum class LightType { Point, Directional, Spot };

class Light : public Subject
{
public:
	Light(LightType type);

	void setPosition(const glm::vec3& position);
	void setDirection(const glm::vec3& direction);
	void setColor(const glm::vec3& color);
	void setAttenuation(float constant, float linear, float quadratic);
	void setCone(float outerAngle, float innerAngle);
	void setMovement(const Transformation* movement);
	void setIndex(int index);

	LightType getType() const;
	glm::vec3 getPosition() const;
	glm::vec3 getDirection() const;
	glm::vec3 getColor() const;
	glm::vec3 getAttenuation() const;
	float getAlpha() const;
	float getBeta() const;
	int getIndex() const;

	void notifyObservers() const override;

private:
	LightType type;
	glm::vec3 position = glm::vec3(0.0f);
	glm::vec3 direction = glm::vec3(0.0f, 0.0f, -1.0f);
	glm::vec3 color = glm::vec3(1.0f);
	glm::vec3 attenuation = glm::vec3(1.0f, 0.09f, 0.032f);
	float alpha = 0.0f;
	float beta = 0.0f;
	const Transformation* movement = nullptr;
	int index = 0;
};
