/**
* @file Shader.cpp
*
* @brief Definition of the Shader class.
*
* @author Adam Hrcek
*
* @login HRC0018
*
* @year 2026
*/

#include "Shader.h"
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <iterator>
#include <string>

Shader::Shader(GLenum shaderType, const char* shaderFile)
{
	id = glCreateShader(shaderType);
	if (id == 0)
	{
		std::cout << "Unable to create shader" << std::endl;
		exit(EXIT_FAILURE);
	}

	std::ifstream file(shaderFile);
	if (!file.is_open())
	{
		std::cout << "Unable to open file " << shaderFile << std::endl;
		glDeleteShader(id);
		exit(EXIT_FAILURE);
	}
	std::string code((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());

	const char* source = code.c_str();
	glShaderSource(id, 1, &source, nullptr);
	glCompileShader(id);

	GLint success;
	glGetShaderiv(id, GL_COMPILE_STATUS, &success);
	if (!success)
	{
		char infoLog[1024];
		glGetShaderInfoLog(id, sizeof(infoLog), nullptr, infoLog);
		std::cout 
			<< "Shader failed:\n" 
			<< infoLog << std::endl;
		glDeleteShader(id);
		exit(EXIT_FAILURE);
	}
}

Shader::~Shader()
{
	glDeleteShader(id);
}

GLuint Shader::getId() const
{
	return id;
}