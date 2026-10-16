/**
 * @file Shader.h
 * @author Adam Hrcek
 * @login HRC0018
 */

#pragma once
#include <glad/gl.h>

class Shader
{
public:
	Shader(GLenum shaderType, const char* shaderFile);
	~Shader();

	Shader(const Shader&) = delete;
	Shader& operator=(const Shader&) = delete;

	GLuint getId() const;

private:
	GLuint id;
};