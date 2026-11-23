/**
 * @file Camera.h
 * @author Adam Hrcek
 * @login HRC0018
 */

#pragma once
#include <glm/vec3.hpp>
#include <glm/mat4x4.hpp>
#include <glm/gtc/constants.hpp>

#include "Observer/Subject.h"

class Camera : public Subject
{
public:
	glm::mat4 getViewMatrix() const;
	glm::mat4 getProjectionMatrix() const;

	void setPosition(const glm::vec3& position);

	void moveForward(float distance);
	void moveRight(float distance);
	void rotate(float deltaAlpha, float deltaFi);

	void setAspectRatio(float aspectRatio);
	glm::vec3 getPosition() const;
	glm::vec3 getTarget() const;

	void notifyObservers() const override;

private:
	glm::vec3 eye = glm::vec3(0.0f);
	glm::vec3 up = glm::vec3(0.0f, 1.0f, 0.0f);

	float alpha = glm::half_pi<float>();
	float fi = -glm::half_pi<float>();

	float fov = 60.0f; // 150.0f;
	float aspectRatio = 4.0f / 3.0f;
	float zNear = 0.1f;
	float zFar = 100.0f;
};
