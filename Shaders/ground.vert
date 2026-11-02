#version 330 core

layout(location = 0) in vec3 position;
layout(location = 1) in vec3 normal;

uniform mat4 modelMatrix = mat4(1.0);
uniform mat4 viewMatrix = mat4(1.0);
uniform mat4 projectionMatrix = mat4(1.0);

out vec3 worldPos;
out vec3 worldNorm;
out vec3 objectColor;

void main()
{
	objectColor = vec3(0.3, 0.25, 0.15);

	vec4 pos = modelMatrix * vec4(position, 1.0);
	worldPos = pos.xyz / pos.w;
	mat3 normalMatrix = transpose(inverse(mat3(modelMatrix)));
	worldNorm = normalize(normalMatrix * normal);
	gl_Position = projectionMatrix * viewMatrix * pos;
}
