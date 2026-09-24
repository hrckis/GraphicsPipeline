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