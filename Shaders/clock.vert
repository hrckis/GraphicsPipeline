#version 330 core

layout(location = 0) in vec3 position;
layout(location = 1) in vec3 normal;
layout(location = 2) in vec3 color;

uniform mat4 modelMatrix = mat4(1.0);
uniform mat4 viewMatrix = mat4(1.0);
uniform mat4 projectionMatrix = mat4(1.0);

uniform mat4 hourRotation = mat4(1.0);
uniform mat4 minuteRotation = mat4(1.0);
uniform mat4 secondRotation = mat4(1.0);

out vec3 worldPos;
out vec3 worldNorm;
out vec3 objectColor;

void main()
{
	mat4 handRotation = mat4(1.0);
	if (color == vec3(0.0, 0.0, 1.0))
		handRotation = hourRotation;
	else if (color == vec3(0.0, 1.0, 0.0))
		handRotation = minuteRotation;
	else if (color == vec3(1.0, 0.0, 0.0))
		handRotation = secondRotation;

	mat4 model = modelMatrix * handRotation;
	vec4 pos = model * vec4(position, 1.0);
	gl_Position = projectionMatrix * viewMatrix * pos;
	worldPos = pos.xyz / pos.w;
	mat3 normalMatrix = transpose(inverse(mat3(model)));
	worldNorm = normalize(normalMatrix * normal);
	objectColor = color == vec3(1.0, 1.0, 0.0) ? vec3(5.0, 195.0, 222.0) / 255.0 : color;
}
