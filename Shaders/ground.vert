#version 330 core

layout(location = 0) in vec3 position;
layout(location = 1) in vec3 normal;
layout(location = 2) in vec2 uv;

uniform mat4 modelMatrix = mat4(1.0);
uniform mat4 viewMatrix = mat4(1.0);
uniform mat4 projectionMatrix = mat4(1.0);

out vec3 worldPos;
out vec3 worldNorm;
out vec2 texCoord;

void main()
{
	vec4 pos = modelMatrix * vec4(position, 1.0);
	worldPos = pos.xyz / pos.w;
	mat3 normalMatrix = transpose(inverse(mat3(modelMatrix)));
	worldNorm = normalize(normalMatrix * normal);
	texCoord = uv * 20.0;
	gl_Position = projectionMatrix * viewMatrix * pos;
}
