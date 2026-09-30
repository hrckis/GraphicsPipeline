#version 330 core

layout(location = 0) in vec3 position;
layout(location = 1) in vec3 color;

uniform vec3 translation;
uniform float scale;
uniform vec3 rotation;   // angles around x, y, z in radians

out vec3 vertexColor;

void main()
{
	vec3 p = position * scale;

	// rotation around the x axis
	float cx = cos(rotation.x);
	float sx = sin(rotation.x);
	p = vec3(p.x,
	         cx * p.y - sx * p.z,
	         sx * p.y + cx * p.z);

	// rotation around the y axis
	float cy = cos(rotation.y);
	float sy = sin(rotation.y);
	p = vec3( cy * p.x + sy * p.z,
	          p.y,
	         -sy * p.x + cy * p.z);

	// rotation around the z axis (rotation in the xy plane)
	float cz = cos(rotation.z);
	float sz = sin(rotation.z);
	p = vec3(cz * p.x - sz * p.y,
	         sz * p.x + cz * p.y,
	         p.z);

	gl_Position = vec4(p + translation, 1.0);
	vertexColor = color;
}