#version 330 core

layout(location = 0) in vec3 position;
layout(location = 1) in vec3 color;
layout(location = 2) in vec3 normal;

uniform mat4 modelMatrix;
uniform mat4 viewMatrix;
uniform mat4 projectionMatrix;

out vec3 worldPos;
out vec3 worldNorm;
out vec3 objectColor;

void main(void)
{
	vec4 pos = modelMatrix * vec4(position, 1.0);
	gl_Position = projectionMatrix * viewMatrix * pos;
	worldPos = pos.xyz / pos.w;
	mat3 normalMatrix = transpose(inverse(mat3(modelMatrix)));
	worldNorm = normalize(normalMatrix * normal);
	objectColor = color;
}
