#version 330 core

in vec3 objectColor;

out vec4 fragColor;

void main(void)
{
	float ambientStrength = 1.0;
	fragColor = vec4(ambientStrength * objectColor, 1.0);
}
