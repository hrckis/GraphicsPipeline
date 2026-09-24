#version 330 core

in vec3 vertexColor;
out vec4 fragColor;

void main()
{
	fragColor = vec4(vertexColor * 0.5 + 0.5, 1.0);
}