#version 330 core

in vec3 texCoord;

uniform samplerCube samplerTexture;

out vec4 fragColor;

void main()
{
	fragColor = texture(samplerTexture, texCoord);
}
