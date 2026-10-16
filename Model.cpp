/**
 * @file Model.cpp
 * @author Adam Hrcek
 * @login HRC0018
 */

#include "Model.h"

Model::Model(const float* points, std::size_t size, const std::vector<GLint>& attributeSizes)
{
	GLint floatsPerVertex = 0;
	for (GLint attributeSize : attributeSizes)
		floatsPerVertex += attributeSize;

	GLsizei stride = (GLsizei)(floatsPerVertex * sizeof(float));
	count = (GLsizei)(size / stride);

	VBO = 0;
	glGenBuffers(1, &VBO);
	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	glBufferData(GL_ARRAY_BUFFER, size, points, GL_STATIC_DRAW);

	VAO = 0;
	glGenVertexArrays(1, &VAO);
	glBindVertexArray(VAO);
	glBindBuffer(GL_ARRAY_BUFFER, VBO);

	GLint offset = 0;
	for (GLuint index = 0; index < attributeSizes.size(); index++)
	{
		glEnableVertexAttribArray(index);
		glVertexAttribPointer(index, attributeSizes[index], GL_FLOAT, GL_FALSE, stride, (GLvoid*)(offset * sizeof(float)));
		offset += attributeSizes[index];
	}
}

Model::~Model()
{
	glDeleteVertexArrays(1, &VAO);
	glDeleteBuffers(1, &VBO);
}

void Model::draw() const
{
	glBindVertexArray(VAO);
	glDrawArrays(GL_TRIANGLES, 0, count);
}
