#include "Transformation.h"

#include "ShaderProgram.h"

Transformation::Transformation(const glm::vec3& translation, float scale, const glm::vec3& rotation)
	: translation(translation), scale(scale), rotation(rotation)
{
}

void Transformation::setUniforms(const ShaderProgram& shaderProgram) const
{
	shaderProgram.setUniform("translation", translation);
	shaderProgram.setUniform("scale", scale);
	shaderProgram.setUniform("rotation", rotation);
}

void Transformation::translate(const glm::vec3& delta)
{
	translation += delta;
}

void Transformation::scaleBy(float factor)
{
	scale *= factor;
}

void Transformation::rotate(const glm::vec3& delta)
{
	rotation += delta;
}