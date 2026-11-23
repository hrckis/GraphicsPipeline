/**
 * @file ShaderProgram.h
 * @author Adam Hrcek
 * @login HRC0018
 */

#pragma once

#include <glad/gl.h>
#include <glm/vec3.hpp>
#include <glm/mat4x4.hpp>

#include "Observer/Observer.h"

class Shader;
class Camera;
class Light;

class ShaderProgram : public Observer
{
public:
	ShaderProgram(const Shader& vertexShader, const Shader& fragmentShader);
	~ShaderProgram();

	ShaderProgram(const ShaderProgram&) = delete;
	ShaderProgram& operator=(const ShaderProgram&) = delete;

	bool setShaderProgram() const;
	void resetShaderProgram() const;

	void setUniform(const char* name, int value) const;
	void setUniform(const char* name, float value) const;
	void setUniform(const char* name, const glm::vec3& value) const;
	void setUniform(const char* name, const glm::mat4& value) const;
	void setNumberOfLights(int count);
	void setAmbient(const glm::vec3& ambient);

	void update(const Camera& camera) override;
	void update(const Light& light) override;

private:
	GLuint id;
	GLint getUniformLocation(const char* name) const;
	bool hasUniform(const char* name) const;
};

