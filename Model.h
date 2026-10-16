/**
 * @file Model.h
 * @author Adam Hrcek
 * @login HRC0018
 */

#pragma once

#include <glad/gl.h>
#include <cstddef>
#include <vector>

class Model
{
public:
	Model(const float* points, std::size_t size, const std::vector<GLint>& attributeSizes = { 3, 3 });
	~Model();

	Model(const Model&) = delete;
	Model& operator=(const Model&) = delete;

	void draw() const;

private:
	GLuint VBO;
	GLuint VAO;
	GLsizei count;
};
