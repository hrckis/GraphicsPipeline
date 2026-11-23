/**
 * @file Camera.cpp
 * @author Adam Hrcek
 * @login HRC0018
 */

#include "Camera.h"

#include <cmath>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>
#include <glm/ext/matrix_transform.hpp>
#include <glm/ext/matrix_clip_space.hpp>

void Camera::notifyObservers() const
{
	for (Observer* observer : observers)
		observer->update(*this);
}

glm::mat4 Camera::getViewMatrix() const
{
	return glm::lookAt(eye, eye + getTarget(), up);
}

glm::mat4 Camera::getProjectionMatrix() const
{
	return glm::perspective(glm::radians(fov), aspectRatio, zNear, zFar);
}

void Camera::setPosition(const glm::vec3& position)
{
	eye = position;
	notifyObservers();
}

void Camera::moveForward(float distance)
{
	eye += getTarget() * distance;
	notifyObservers();
}

void Camera::moveRight(float distance)
{
	eye += glm::normalize(glm::cross(getTarget(), up)) * distance;
	notifyObservers();
}

void Camera::rotate(float deltaAlpha, float deltaFi)
{
	alpha = glm::clamp(alpha + deltaAlpha, 0.1f, glm::pi<float>() - 0.1f);
	fi += deltaFi;
	notifyObservers();
}

void Camera::setAspectRatio(float ratio)
{
	aspectRatio = ratio;
	notifyObservers();
}

glm::vec3 Camera::getTarget() const
{
	glm::vec3 target;
	target.x = std::sin(alpha) * std::cos(fi);
	target.y = std::cos(alpha);
	target.z = std::sin(alpha) * std::sin(fi);
	return target;
}

glm::vec3 Camera::getPosition() const
{
	return eye;
}
