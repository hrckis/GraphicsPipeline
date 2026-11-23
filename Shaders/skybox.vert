#version 330 core

layout(location = 0) in vec3 position;

uniform mat4 viewMatrix = mat4(1.0);
uniform mat4 projectionMatrix = mat4(1.0);
uniform vec3 cameraPosition;

out vec3 texCoord;

void main()
{
	gl_Position = projectionMatrix * viewMatrix * vec4(position + cameraPosition, 1.0);
	texCoord = position;
}
