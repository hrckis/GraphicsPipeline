#version 330 core

layout(location = 0) in vec3 position;
layout(location = 1) in vec3 normal;

uniform mat4 modelMatrix = mat4(1.0);
uniform mat4 viewMatrix = mat4(1.0);
uniform mat4 projectionMatrix = mat4(1.0);

out vec3 vertexColor;
out vec3 vertexNormal;

void main()
{
	if (gl_VertexID >= 36444)
		vertexColor = vec3(0.2, 0.6, 0.1);
	else
		vertexColor = vec3(0.4, 0.25, 0.1);

	vertexNormal = mat3(modelMatrix) * normal;
	gl_Position = projectionMatrix * viewMatrix * modelMatrix * vec4(position, 1.0);
}
