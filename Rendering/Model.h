/**
* @file Model.h
*
* @brief Declaration of the Model class.
*
* @author Adam Hrcek
*
* @login HRC0018
*
* @year 2026
*/

#pragma once

#include <glad/gl.h>
#include <cstddef>

class Model
{
public:
	Model(const void* points, std::size_t size, int floatsPerVertex = 6);

	void draw() const;

private:
	GLuint VBO;
	GLuint VAO;
	GLsizei count;
};