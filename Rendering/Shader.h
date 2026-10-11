/**
* @file Shader.h
* 
* @brief Declaration of the Shader class.
* 
* @author Adam Hrcek
* 
* @login HRC0018
* 
* @year 2026
*/

#pragma once
#include <glad/gl.h>

class Shader
{
public:
	Shader(GLenum shaderType, const char* shaderFile);
	~Shader();

	GLuint getId() const;

private:
	GLuint id;
};