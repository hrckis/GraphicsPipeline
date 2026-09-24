#include "ShaderProgram.h"

#include <cstdlib>
#include <iostream>

#include "Shader.h"

ShaderProgram::ShaderProgram(const char* vertexShaderPath, const char* fragmentShaderPath)
{
	//Create and compile the vertex and fragment shaders
	Shader vertexShader(GL_VERTEX_SHADER, vertexShaderPath);
	Shader fragmentShader(GL_FRAGMENT_SHADER, fragmentShaderPath);

	//Create and link the shader program 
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

void ShaderProgram::use() const
{
	glUseProgram(id);
}