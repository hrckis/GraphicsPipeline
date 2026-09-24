#pragma once

#include <glad/gl.h>
#include <cstddef>

class Model
{
public:
	Model(const void* points, std::size_t size);

	void draw() const;

private:
	GLuint VBO;
	GLuint VAO;
	GLsizei count;
};