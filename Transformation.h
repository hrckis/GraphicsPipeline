#pragma once

#include <glm/vec3.hpp>

class ShaderProgram;

class Transformation
{
public:
	Transformation(const glm::vec3& translation, float scale, const glm::vec3& rotation);

	void setUniforms(const ShaderProgram& shaderProgram) const;

	void translate(const glm::vec3& delta);
	void scaleBy(float factor);
	void rotate(const glm::vec3& delta);

private:
	glm::vec3 translation;
	float scale;
	glm::vec3 rotation;
};
