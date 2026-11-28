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
	glDeleteBuffers(1, &instanceVBO);
}

void Model::setInstances(const std::vector<glm::mat4>& matrices)
{
	instanceCount = (GLsizei)matrices.size();

	glGenBuffers(1, &instanceVBO);
	glBindVertexArray(VAO);
	glBindBuffer(GL_ARRAY_BUFFER, instanceVBO);
	glBufferData(GL_ARRAY_BUFFER, matrices.size() * sizeof(glm::mat4), matrices.data(), GL_STATIC_DRAW);

	for (GLuint i = 0; i < 4; i++)
	{
		glEnableVertexAttribArray(3 + i);
		glVertexAttribPointer(3 + i, 4, GL_FLOAT, GL_FALSE, sizeof(glm::mat4), (GLvoid*)(i * sizeof(glm::vec4)));
		glVertexAttribDivisor(3 + i, 1);
	}
}

void Model::draw() const
{
	glBindVertexArray(VAO);
	if (instanceCount > 0)
		glDrawArraysInstanced(GL_TRIANGLES, 0, count, instanceCount);
	else
		glDrawArrays(GL_TRIANGLES, 0, count);
}
