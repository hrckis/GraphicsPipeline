/**
 * @file CubeMap.h
 * @author Adam Hrcek
 * @login HRC0018
 */

#pragma once

#include <glad/gl.h>
#include <vector>

class CubeMap
{
public:
	CubeMap(const std::vector<const char*>& faces, GLuint unit);
	~CubeMap();

	CubeMap(const CubeMap&) = delete;
	CubeMap& operator=(const CubeMap&) = delete;

	void bind() const;
	GLuint getUnit() const;

private:
	GLuint id = 0;
	GLuint unit;
};
