#pragma once

#include <glad/gl.h>

class ShaderProgram
{
public:
	ShaderProgram(const char* vertexShaderPath, const char* fragmentShaderPath);
	~ShaderProgram();

	void use() const;

private:
	GLuint id;
};

