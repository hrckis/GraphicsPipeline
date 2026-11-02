/**
 * @file ShaderProgram.cpp
 * @author Adam Hrcek
 * @login HRC0018
 */

#include "ShaderProgram.h"
#include "Shader.h"
#include "Camera.h"
#include "Light.h"
#include <cstdlib>
#include <iostream>
#include <glm/gtc/type_ptr.hpp>

ShaderProgram::ShaderProgram(const Shader& vertexShader, const Shader& fragmentShader)
{
	id = glCreateProgram();
	glAttachShader(id, vertexShader.getId());
	glAttachShader(id, fragmentShader.getId());
	glLinkProgram(id);

	GLint success;
	glGetProgramiv(id, GL_LINK_STATUS, &success);
	if (!success)
	{
		char infoLog[1024];
		glGetProgramInfoLog(id, sizeof(infoLog), nullptr, infoLog);
		std::cout 
			<< "Shader program link failed:\n" 
			<< infoLog << std::endl;
		glDeleteProgram(id);
		exit(EXIT_FAILURE);
	}
}

ShaderProgram::~ShaderProgram()
{
	glDeleteProgram(id);
}

bool ShaderProgram::setShaderProgram() const
{
	if (id == 0) return false;
	glUseProgram(id);
	return true;
}

void ShaderProgram::resetShaderProgram() const
{
	glUseProgram(0);
}

GLint ShaderProgram::getUniformLocation(const char* name) const
{
	GLint location = glGetUniformLocation(id, name);
	if (location == -1) 
	{
		std::cout << "Uniform '" << name << "' not found in shader program" << std::endl;
	}

	return location;
}

bool ShaderProgram::hasUniform(const char* name) const
{
	return glGetUniformLocation(id, name) != -1;
}

void ShaderProgram::setUniform(const char* name, float value) const
{
	GLint location = getUniformLocation(name);
	if (location != -1) 
	{
		glUniform1f(location, value);
	}
}

void ShaderProgram::setUniform(const char* name, const glm::vec3& value) const
{
	GLint location = getUniformLocation(name);
	if (location != -1) 
	{
		glUniform3f(location, value.x, value.y, value.z);
	}
}

void ShaderProgram::setUniform(const char* name, const glm::mat4& value) const
{
	GLint location = getUniformLocation(name);
	if (location != -1)
	{
		glUniformMatrix4fv(location, 1, GL_FALSE, glm::value_ptr(value));
	}
}

void ShaderProgram::update(const Camera& camera)
{
	setShaderProgram();
	setUniform("viewMatrix", camera.getViewMatrix());
	setUniform("projectionMatrix", camera.getProjectionMatrix());
	if (hasUniform("cameraPosition")) setUniform("cameraPosition", camera.getPosition());
	resetShaderProgram();
}

void ShaderProgram::update(const Light& light)
{
	setShaderProgram();
	if (hasUniform("lightPosition")) setUniform("lightPosition", light.getPosition());
	if (hasUniform("lightColor")) setUniform("lightColor", light.getColor());
	if (hasUniform("lightAttenuation")) setUniform("lightAttenuation", light.getAttenuation());
	resetShaderProgram();
}
