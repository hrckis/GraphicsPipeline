#version 330 core

layout(location = 0) in vec3 position;
layout(location = 1) in vec3 normal;
layout(location = 3) in mat4 instanceMatrix;     // 3, 4, 5, 6

uniform mat4 modelMatrix = mat4(1.0);
uniform mat4 viewMatrix = mat4(1.0);
uniform mat4 projectionMatrix = mat4(1.0);

out vec3 worldPos;
out vec3 worldNorm;
out vec3 objectColor;

void main()
{
	objectColor = vec3(0.1, 0.4, 0.1);

	mat4 model = modelMatrix * instanceMatrix;
	vec4 pos = model * vec4(position, 1.0);
	worldPos = pos.xyz / pos.w;
	mat3 normalMatrix = transpose(inverse(mat3(model)));
	worldNorm = normalize(normalMatrix * normal);
	gl_Position = projectionMatrix * viewMatrix * pos;
}
