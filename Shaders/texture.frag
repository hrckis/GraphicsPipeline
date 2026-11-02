#version 330 core

in vec2 texCoord;

uniform sampler2D samplerTexture;

out vec4 fragColor;

void main()
{
	fragColor = texture(samplerTexture, texCoord);
}