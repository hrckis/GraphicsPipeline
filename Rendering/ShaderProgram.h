/**
* @file ShaderProgram.h
*
* @brief Declaration of the ShaderProgram class.
*
* @author Adam Hrcek
*
* @login HRC0018
*
* @year 2026
*/

#pragma once

#include <glad/gl.h>
#include <glm/vec3.hpp>
#include <glm/mat4x4.hpp>

class Shader;

class ShaderProgram
{
public:
	ShaderProgram(const Shader& vertexShader, const Shader& fragmentShader);
	~ShaderProgram();

	bool setShaderProgram() const;

	void setUniform(const char* name, float value) const;
	void setUniform(const char* name, const glm::vec3& value) const;
	void setUniform(const char* name, const glm::mat4& value) const;

private:
	GLuint id;

	GLint getUniformLocation(const char* name) const;
};

