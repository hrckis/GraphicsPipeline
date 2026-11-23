/**
 * @file Texture.h
 * @author Adam Hrcek
 * @login HRC0018
 */

#pragma once

#include <glad/gl.h>

class Texture
{
public:
	Texture(const char* path, GLuint unit);
	~Texture();

	Texture(const Texture&) = delete;
	Texture& operator=(const Texture&) = delete;

	void bind() const;
	GLuint getUnit() const;

private:
	GLuint id = 0;
	GLuint unit;
};
