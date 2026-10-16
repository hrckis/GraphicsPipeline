/**
 * @file Shader.cpp
 * @author Adam Hrcek
 * @login HRC0018
 */

#include "Shader.h"
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <iterator>
#include <string>

static std::string readFile(const char* path)
{
	std::ifstream file(path);
	if (!file.is_open())
	{
		std::cout << "Unable to open file " << path << std::endl;
		exit(EXIT_FAILURE);
	}
	return std::string((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());
}

Shader::Shader(GLenum shaderType, const char* shaderFile)
{
	std::string code = readFile(shaderFile);

	id = glCreateShader(shaderType);
	if (id == 0)
	{
		std::cout << "Unable to create shader" << std::endl;
		exit(EXIT_FAILURE);
	}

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