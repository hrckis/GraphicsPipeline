/**
 * @file CubeMap.cpp
 * @author Adam Hrcek
 * @login HRC0018
 */

#include "CubeMap.h"
#include <iostream>
#include <stb_image.h>

CubeMap::CubeMap(const std::vector<const char*>& faces, GLuint unit)
	: unit(unit)
{
	glActiveTexture(GL_TEXTURE0 + unit);
	glGenTextures(1, &id);
	glBindTexture(GL_TEXTURE_CUBE_MAP, id);

	stbi_set_flip_vertically_on_load(false);
	for (GLuint i = 0; i < faces.size(); i++)
	{
		int width = 0, height = 0, channels = 0;
		unsigned char* data = stbi_load(faces[i], &width, &height, &channels, 4);
		if (!data)
		{
			std::cout << "Error loading texture: " << faces[i] << std::endl;
		}

		glTexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_X + i, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);
		stbi_image_free(data);
	}

	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);
}

CubeMap::~CubeMap()
{
	glDeleteTextures(1, &id);
}

void CubeMap::bind() const
{
	glActiveTexture(GL_TEXTURE0 + unit);
	glBindTexture(GL_TEXTURE_CUBE_MAP, id);
}

GLuint CubeMap::getUnit() const
{
	return unit;
}
