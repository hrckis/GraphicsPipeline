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
	if (gl_VertexID >= 36444)
		objectColor = vec3(0.2, 0.6, 0.1);
	else
		objectColor = vec3(0.4, 0.25, 0.1);

	vec4 pos = modelMatrix * vec4(position, 1.0);
	worldPos = pos.xyz / pos.w;
	mat3 normalMatrix = mat3(transpose(inverse(modelMatrix)));
	worldNorm = normalize(normalMatrix * normal);
	gl_Position = projectionMatrix * viewMatrix * pos;
}
